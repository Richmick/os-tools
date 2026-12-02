module;
	#include <os-tools/os_macro.hpp>
	#include <os-tools/winapi/deps.hpp>
module os.winapi;

#ifdef _WIN32
import std;

winapi::dll::dll(dll&& rhs) noexcept:
	native_(rhs.release_handle())
{}
winapi::dll::dll(native_handle_type h) noexcept:
	native_(h)
{}
winapi::dll::dll(const char* name)
{
	THROW_IF_ERR_CTOR(dll, "failed to load library", name);
}
winapi::dll::dll(const char_t* name)
{
	THROW_IF_ERR_CTOR(dll, "failed to load library", name);
}
winapi::dll::dll(const char* name, std::error_code& err) noexcept:
	dll(winapi::calls::LoadLibraryExA(name, nullptr, LOAD_LIBRARY_AS_DATAFILE))
{
	process_error(operator bool(), err);
}
winapi::dll::dll(const char_t* name, std::error_code& err) noexcept:
	dll(winapi::calls::LoadLibraryExW(name, nullptr, LOAD_LIBRARY_AS_DATAFILE))
{
	process_error(operator bool(), err);
}
winapi::dll::dll(const std::string& name):
	dll(name.data())
{}
winapi::dll::dll(const std::string& name, std::error_code& err) noexcept:
	dll(name.data(), err)
{}
winapi::dll::dll(const string& name):
	dll(name.data())
{}
winapi::dll::dll(const string& name, std::error_code& err) noexcept:
	dll(name.data(), err)
{}
winapi::dll::~dll()
{
	close_handle();
}
winapi::dll& winapi::dll::operator=(dll&& rhs)
{
	dll temp{std::move(*this)};
	native_ = rhs.release_handle();
	return *this;
}

winapi::dll winapi::dll::locate(const char* name)
{
	THROW_IF_ERR_PROXY(locate, "failed to locate module (dll)", name);
}
winapi::dll winapi::dll::locate(const std::string& name)
{
	THROW_IF_ERR_PROXY(locate, "failed to locate module (dll)", name);
}
winapi::dll winapi::dll::locate(const char* name, std::error_code& err) noexcept
{
	native_handle_type result{};
	process_error(winapi::calls::GetModuleHandleExA(0, name, &result), err);
	return dll{result};
}
winapi::dll winapi::dll::locate(const std::string& name, std::error_code& err) noexcept
{
	return locate(name.data(), err);
}
winapi::dll winapi::dll::locate(const char_t* name)
{
	THROW_IF_ERR_PROXY(locate, "failed to locate module (dll)", name);
}
winapi::dll winapi::dll::locate(const string& name)
{
	THROW_IF_ERR_PROXY(locate, "failed to locate module (dll)", name);
}
winapi::dll winapi::dll::locate(const char_t* name, std::error_code& err) noexcept
{
	native_handle_type result{};
	process_error(winapi::calls::GetModuleHandleExW(0, name, &result), err);
	return dll{result};
}
winapi::dll winapi::dll::locate(const string& name, std::error_code& err) noexcept
{
	return locate(name.data(), err);
}

winapi::dll::native_handle_type winapi::dll::native_handle() const noexcept
{
	return native_;
}
winapi::dll::native_handle_type winapi::dll::release_handle() noexcept
{
	return std::exchange(native_, {});
}
void winapi::dll::close_handle() noexcept
{
	if (operator bool())
	{
		winapi::calls::FreeLibrary(native_);
	}
}
bool winapi::dll::close_handle(std::error_code& err) noexcept
{
	return process_error(!operator bool() || winapi::calls::FreeLibrary(native_), err);
}
winapi::dll::operator bool() const noexcept
{
	return native_ != native_handle_type{};
}
#endif
