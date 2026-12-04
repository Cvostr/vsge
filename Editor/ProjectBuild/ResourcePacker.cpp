#include "ResourcePacker.hpp"
#include <Resources/ResourceCache.hpp>
#include <Core/FileLoader.hpp>
#include <MonoScripting/MonoScriptStorage.hpp>
#include <Core/ByteSerialize.hpp>
#include <Scene/SceneSerialization.hpp>
#include <Engine/Application.hpp>
#include <EditorLayers/EditorLayer.hpp>

using namespace VSGEditor;
using namespace VSGE;

#define MEGS_2_BYTES 1024 * 1024

ResourcePacker::ResourcePacker() {
    _finished = true;
    _written_bytes = 0;
    _current_bundle = 0;
    _bundle_file_split_size = 100;
    _bundle_name_prefix = "bundle";
    _textureCompressFormat = BC7;

    _total = 0;
    _completed = 0;

    _bundle_stream.exceptions(std::ios::badbit | std::ios::failbit);

    SetThreadName("resource_packer");
}

void ResourcePacker::SetOutputBundleDirectoryPath(const std::string& path){
    _output_dir = path;
    if (_output_dir[_output_dir.size() - 1] != '/')
        _output_dir.push_back('/');
}

void ResourcePacker::THRFunc() {
    try {
        Write();
    }
    catch (const std::exception& ex) {
        *this << ex.what();
    }
}

bool ResourcePacker::CompileAndWriteScripts()
{
    *this << "Compiling scripts\n";
    while (!MonoScriptStorage::Get()->IsScriptingReady());

    *this << "Writing scripts\n";
    //write scripts dll
    {

        byte* file_data = nullptr;
        uint64 file_size = 0;

        std::string output_file = _output_dir + "runtime.dll";

        bool result = LoadFile(MonoScriptStorage::Get()->GetDllOutputPath(), (char**)&file_data, &file_size);
        if (result) {
            std::ofstream scripts_stream;
            scripts_stream.exceptions(std::ios::badbit | std::ios::failbit);
            scripts_stream.open(output_file, std::ios::binary);

            scripts_stream.write((char*)file_data, file_size);
            scripts_stream.close();
        }
        else {
            *this << "Error copying file \'" << MonoScriptStorage::Get()->GetDllOutputPath() << "\' to \'" << output_file << "\' !\n";
            return false;
        }

        SAFE_RELEASE_ARR(file_data);

        result = LoadFile(MonoScriptStorage::Get()->GetApiDllPath(), (char**)&file_data, &file_size);
        if (result) {
            std::string output_file = _output_dir + "api.dll";
            std::ofstream scripts_stream(output_file, std::ios::binary);
            scripts_stream.write((char*)file_data, file_size);
            scripts_stream.close();
        }
        else {
            *this << "Error copying file \'" << MonoScriptStorage::Get()->GetApiDllPath() << "\' to \'" << output_file << "\' !\n";
            return false;
        }

        SAFE_RELEASE_ARR(file_data);
    }

    return true;
}

void ResourcePacker::Write()
{
    _output_log.clear();
    _finished = false;
    _written_bytes = 0;
    _current_bundle = 0;
    _map_entries.clear();

    Application* app = Application::Get();
    ResourceCache* cache = ResourceCache::Get();
    EditorLayer* el = app->GetLayer<EditorLayer>();

    if (!CompileAndWriteScripts()) {
        *this << "Error building project\n";
        _finished = true;
        return;
    }
    
    std::string project_name = el->GetProject().getSettings().getProjectName();
    Guid main_scene = el->GetProject().getSettings().getStartupSceneResource().GetId();
 
    // Reset progress on Writing resources stage
    ResetStageProgress(cache->GetResourcesCount());

    for (uint32 resource_i = 0; resource_i < cache->GetResourcesCount(); resource_i++) {
        Resource* resource = cache->GetResources()[resource_i];

        if (resource->IsDefault())
            continue;

        *this << "Writing resource " << resource->GetName() << "\n";

        //��������� ����
        byte* file_data = nullptr;
        size_t file_size = 0;
        bool result = LoadFile(resource->GetDataDescription().file_path, (char**)&file_data, (uint64*)&file_size);
        if (result) 
        {
            if (resource->GetResourceType() == RESOURCE_TYPE_TEXTURE)
            {
                // Convert to VSTX and compress
                ProcessedTexture texture;
                ProcessTexture(file_data, file_size, texture);
                SAFE_RELEASE_ARR(file_data);

                // Compress Texture to appropriate GPU format, if needed
                CompressTexture(texture, _textureCompressFormat);

                texture.DumpAsVSTX(&file_data, file_size);
            }

            CheckForBundleOverflow();
            MapEntry entry;
            entry.resource_name = resource->GetName();
            entry.resourceId = resource->getId();
            entry.type = resource->GetResourceType();
            entry.offset = _written_bytes;
            entry.size = file_size;
            WriteFileToBundle(file_data, file_size);

            entry.bundle_index = _current_bundle - 1;
            _map_entries.push_back(entry);
        }

        _completed++;

        SAFE_RELEASE_ARR(file_data);
    }
    _bundle_stream.close();
    
    *this << "Writing map file\n";

    ByteSerialize serializer;
    std::ofstream map_stream(_output_dir + "resources.map", std::ios::binary);
    serializer.Serialize(std::string("__bundles__"));
    for (uint32 bundle_i = 0; bundle_i < _current_bundle; bundle_i++) {
        std::string bundle_name = _bundle_name_prefix + "." + std::to_string(bundle_i);
        serializer.Serialize(bundle_name);
    }
    //write __data__ header
    serializer.Serialize(std::string("__data__"));
    serializer.Serialize((uint64)_map_entries.size());

    for (MapEntry& entry : _map_entries) 
    {
        serializer.Serialize(entry.resourceId);
        serializer.Serialize(entry.type);
        serializer.Serialize(entry.resource_name);
        serializer.Serialize(entry.bundle_index);
        serializer.Serialize(entry.offset);
        serializer.Serialize(entry.size);
    }

    map_stream.write((char*)serializer.GetBytes(), serializer.GetSerializedSize());
    map_stream.close();

    //writing manifest
    std::ofstream manifest_stream(_output_dir + "app.manifest", std::ios::binary);
    serializer.Clear();
    serializer.Serialize(project_name);
    serializer.Serialize(main_scene);
    manifest_stream.write((char*)serializer.GetBytes(), serializer.GetSerializedSize());
    manifest_stream.close();

    *this << "Done\n";
    _finished = true;
}

bool ResourcePacker::IsFinished() {
    return _finished;
}

const std::string& ResourcePacker::GetOutput() {
    return _output_log;
}

size_t ResourcePacker::GetTotal() {
    return _total;
}

size_t ResourcePacker::GetCompleted() {
    return _completed;
}

uint32 ResourcePacker::GetBundleFileSplitSizeMegs() {
    return _bundle_file_split_size;
}

void ResourcePacker::SetBundleFileSplitSizeMegs(uint32 size) {
    _bundle_file_split_size = size;
}

TargetTextureFormat ResourcePacker::GetTextureCompressFormat() {
    return _textureCompressFormat;
}

void ResourcePacker::SetTextureCompressFormat(TargetTextureFormat format) {
    _textureCompressFormat = format;
}

void ResourcePacker::CheckForBundleOverflow() {
    if (_written_bytes >= _bundle_file_split_size * MEGS_2_BYTES || !_bundle_stream.is_open()) {
        //check, if stream opened, then close it
        if (_bundle_stream.is_open())
            _bundle_stream.close();

        std::string output_file = _output_dir + _bundle_name_prefix + "." + std::to_string(_current_bundle);
        _bundle_stream.open(output_file, std::ios::binary);
        _current_bundle++;
        _written_bytes = 0;
    }
}

void ResourcePacker::WriteFileToBundle(byte* data, uint32 size) {
    _bundle_stream.write((char*)data, size);
    _written_bytes += size;
}

void ResourcePacker::ResetStageProgress(size_t total)
{
    _total = total;
    _completed = 0;
}