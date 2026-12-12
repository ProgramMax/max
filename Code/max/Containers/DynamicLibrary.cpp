// Copyright 2026, The max Contributors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "DynamicLibrary.hpp"

#include <utility>


namespace {

	void AttemptToFreeLibrary(HMODULE module_handle) noexcept {
		if (module_handle != NULL) {
			auto result = FreeLibrary(module_handle);
			if (result == 0) {
				//GetLastError();
			}
		}
	}

} // anonymous namespace

namespace max
{
namespace v0
{
namespace Containers
{

	DynamicLibrary::DynamicLibrary(HMODULE module_handle) noexcept
		: module_handle_(std::move(module_handle))
	{}

	DynamicLibrary::DynamicLibrary(DynamicLibrary&& rhs) noexcept
		: module_handle_(std::move(rhs.module_handle_))
	{
		rhs.module_handle_ = NULL;
	}

	DynamicLibrary::~DynamicLibrary() noexcept {
		AttemptToFreeLibrary(module_handle_);
	}

	DynamicLibrary& DynamicLibrary::operator=(DynamicLibrary&& rhs) noexcept {
		AttemptToFreeLibrary(module_handle_);

		module_handle_ = std::move(rhs.module_handle_);
		rhs.module_handle_ = NULL;

		return *this;
	}

	std::expected<void*, DynamicLibrary::GetFunctionPointerError> DynamicLibrary::GetFunctionPointer(std::string_view name) noexcept {
		auto function_pointer = GetProcAddress(module_handle_, name.data());
		if (function_pointer == NULL) {
			//GetLastError();
			return std::unexpected(GetFunctionPointerError::CouldNotGetFunctionPointer);
		}

		return function_pointer;
	}


	std::expected<DynamicLibrary, CreateDynamicLibraryError> CreateDynamicLibrary(std::string_view name) noexcept {
		HMODULE library = LoadLibraryA(name.data());
		if (library == NULL) {
			//GetLastError();
			return std::unexpected(CreateDynamicLibraryError::CouldNotCreateDynamicLibrary);
		}

		return DynamicLibrary(std::move(library));
	}

} // namespace Containers
} // namespace v0
} // namespace max