// Copyright 2026, The max Contributors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MAX_CONTAINERS_DYNAMICLIBRARY_HPP
#define MAX_CONTAINERS_DYNAMICLIBRARY_HPP

#include <max/Compiling/CurrentVersionNamespace.hpp>
#include <expected>
#include <string_view>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

namespace max
{
MAX_CURRENT_VERSION_NAMESPACE_BEGIN( v0 )
{
namespace Containers
{

	class DynamicLibrary {
	public:
		explicit DynamicLibrary(HMODULE module_handle) noexcept;
		DynamicLibrary(DynamicLibrary&& rhs) noexcept;
		~DynamicLibrary() noexcept;

		DynamicLibrary& operator =(DynamicLibrary&& rhs) noexcept;

		enum class GetFunctionPointerError {
			CouldNotGetFunctionPointer,
		};
		std::expected<void*, GetFunctionPointerError> GetFunctionPointer(std::string_view name) noexcept;

	private:
		HMODULE module_handle_;
	};


	enum class CreateDynamicLibraryError {
		CouldNotCreateDynamicLibrary,
	};
	std::expected<DynamicLibrary, CreateDynamicLibraryError> CreateDynamicLibrary(std::string_view name) noexcept;

} // namespace Containers
} // MAX_CURRENT_VERSION_NAMESPACE_BEGIN( v0 )
MAX_CURRENT_VERSION_NAMESPACE_END( v0 )
} // namespace max

#endif // #ifndef MAX_CONTAINERS_DYNAMICLIBRARY_HPP