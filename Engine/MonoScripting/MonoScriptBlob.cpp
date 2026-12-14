#include "MonoScriptBlob.hpp"
#include "MonoScriptingLayer.hpp"
#include <Core/Logger.hpp>
#include <stdexcept>
#include <string.h>

using namespace VSGE;

MonoScriptBlob::MonoScriptBlob() :
	m_assembly(nullptr),
	m_image(nullptr),
	m_ApiImage(nullptr)
{

}

MonoScriptBlob::~MonoScriptBlob() {
	ClearDescs();
}

void MonoScriptBlob::ClearDescs() {
	for (auto class_desc : m_class_descs) {
		delete class_desc;
	}
	m_class_descs.clear();
}


void MonoScriptBlob::Release() 
{
	m_assembly = nullptr;
	m_image = nullptr;
	m_ApiImage = nullptr;
}

MonoAssembly* MonoScriptBlob::GetAssembly() {
	return m_assembly;
}

MonoImage* MonoScriptBlob::GetImage() {
	return m_image;
}

MonoImage* MonoScriptBlob::GetApiImage() {
	return m_ApiImage;
}

MonoClassDesc* MonoScriptBlob::GetMonoClassDesc(const std::string& class_name, const std::string& namespace_name) {
	for (auto& desc : m_class_descs) {
		if (desc->GetName() == class_name)
			return desc;
	}
	return nullptr;
}

const std::vector<MonoClassDesc*>& MonoScriptBlob::GetClassesDescs() const {
	return m_class_descs;
}

int MonoScriptBlob::LoadFromFile(const std::string& path) 
{
	m_assembly = mono_domain_assembly_open(MonoScriptingLayer::Get()->GetDomain(), path.c_str());
	if (!m_assembly)
	{
		return 1;
	}

	m_image = mono_assembly_get_image(m_assembly);
	if (!m_image)
	{
		return 2;
	}

	BuildMonoClassDescsList();

	m_ApiImage = GetDependencyImage("api");
	
	return 0;
}

MonoMethod* MonoScriptBlob::GetMethodByDescription(MonoMethodDesc* method_desc) 
{
	if (m_image == nullptr) {
		throw std::runtime_error("m_image is null");
	}

	return mono_method_desc_search_in_image(method_desc, m_image);
}

void MonoScriptBlob::BuildMonoClassDescsList() {
	ClearDescs();

	const MonoTableInfo* table_info = mono_image_get_table_info(m_image, MONO_TABLE_TYPEDEF);
	//get count of c# classes
	int rows = mono_table_info_get_rows(table_info);

	for (int i = 0; i < rows; i++)
	{
		MonoClass* _class = nullptr;
		uint32_t cols[MONO_TYPEDEF_SIZE];
		mono_metadata_decode_row(table_info, i, cols, MONO_TYPEDEF_SIZE);
		const char* name = mono_metadata_string_heap(m_image, cols[MONO_TYPEDEF_NAME]);
		const char* name_space = mono_metadata_string_heap(m_image, cols[MONO_TYPEDEF_NAMESPACE]);
		_class = mono_class_from_name(m_image, name_space, name);
		
		if (_class == nullptr) {
			Logger::Log(LogType::LOG_TYPE_ERROR) << "Error processing compiled Mono DLL. Class with name " << name << " is NULL\n";
			Logger::Log(LogType::LOG_TYPE_ERROR) << "Perhaps, api.dll is missing\n";
			continue;
		}

		MonoClassDesc* desc = new MonoClassDesc(_class);
		m_class_descs.push_back(desc);
	}
}

MonoImage* MonoScriptBlob::GetDependencyImage(const char* targetAssemblyName)
{
	const MonoTableInfo* table = mono_image_get_table_info(m_image, MONO_TABLE_ASSEMBLYREF);
	int rows = mono_table_info_get_rows(table);

	for (int i = 0; i < rows; ++i)
	{
		uint32_t cols[MONO_ASSEMBLYREF_SIZE];
		mono_metadata_decode_row(table, i, cols, MONO_ASSEMBLYREF_SIZE);

		// name of dependency (without .dll)
		const char* refName = mono_metadata_string_heap(m_image, cols[MONO_ASSEMBLYREF_NAME]);

		if (strcmp(refName, targetAssemblyName) == 0)
		{
			MonoAssemblyName* aname = mono_assembly_name_new(refName);
			MonoAssembly* loaded = mono_assembly_loaded(aname);
			mono_assembly_name_free(aname);

			if (loaded)
				return mono_assembly_get_image(loaded);
		}
	}

	return nullptr;
}

MonoClass* MonoScriptBlob::GetApiClass(const std::string& className)
{
	return mono_class_from_name(m_ApiImage, "", className.c_str());
}