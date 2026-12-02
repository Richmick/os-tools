export module os.winapi:dll;

#ifdef _WIN32
import std;
import :aliases;

namespace winapi
{
	class dll
	{
	public:
		using native_handle_type = hmodule_t;
		dll() = default;
		dll(dll&& rhs) noexcept;
		dll(const dll& rhs) = delete;
		explicit dll(native_handle_type h) noexcept;
		explicit dll(const char* name);
		explicit dll(const char* name, std::error_code& err) noexcept;
		explicit dll(const char_t* name);
		explicit dll(const char_t* name, std::error_code& err) noexcept;
		explicit dll(const std::string& name);
		explicit dll(const std::string& name, std::error_code& err) noexcept;
		explicit dll(const string& name);
		explicit dll(const string& name, std::error_code& err) noexcept;
		~dll();
		dll& operator=(dll&& rhs);
		dll& operator=(const dll& rhs) = delete;

		static dll locate(const char_t* name);
		static dll locate(const char_t* name, std::error_code& err) noexcept;
		static dll locate(const string& name);
		static dll locate(const string& name, std::error_code& err) noexcept;

		static dll locate(const char* name);
		static dll locate(const char* name, std::error_code& err) noexcept;
		static dll locate(const std::string& name);
		static dll locate(const std::string& name, std::error_code& err) noexcept;

		native_handle_type native_handle() const noexcept;
		native_handle_type release_handle() noexcept;
		void close_handle() noexcept; ///< Errors are ignored
		bool close_handle(std::error_code& err) noexcept;
		operator bool() const noexcept;
		
	private:
		native_handle_type native_{};
	};
}
#endif
