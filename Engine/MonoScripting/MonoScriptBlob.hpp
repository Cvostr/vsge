#pragma once

#include <string>
#include <mono/metadata/appdomain.h>
#include <mono/jit/jit.h>
#include <mono/metadata/assembly.h>
#include <mono/metadata/loader.h>
#include <mono/metadata/debug-helpers.h>
#include <Core/VarTypes/Base.hpp>
#include "MonoClassDesc.hpp"

namespace VSGE {

	class MonoScriptBlob {
	private:
		MonoAssembly* m_assembly;
		MonoImage* m_image;
		MonoImage* m_ApiImage;
		std::vector<MonoClassDesc*> m_class_descs;

		void ClearDescs();
		void BuildMonoClassDescsList();
		MonoImage* GetDependencyImage(const char* targetAssemblyName);
	public:

		MonoScriptBlob();
		~MonoScriptBlob();

		MonoAssembly* GetAssembly();
		MonoImage* GetImage();
		MonoImage* GetApiImage();
		MonoClassDesc* GetMonoClassDesc(const std::string& class_name, const std::string& namespace_name = "");
		const std::vector<MonoClassDesc*>& GetClassesDescs() const;

		MonoClass* GetApiClass(const std::string& className);

		/// <summary>
		/// Just reset all internal pointers to Assembly, Image, ApiImage to NULL
		/// Because all associated resources are released by mono_domain_unload
		/// </summary>
		void Release();

		/// <summary>
		/// Initialize this blob from .dll C# file
		/// </summary>
		/// <param name="path">filepath to .dll in filesystem</param>
		/// <returns>0 - success, 1 - assembly load failed, 2 - image load failed</returns>
		int LoadFromFile(const std::string& path);
		MonoMethod* GetMethodByDescription(MonoMethodDesc* method_desc);
	};
}