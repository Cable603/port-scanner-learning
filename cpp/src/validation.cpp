// Convert raw CLI values into bounded settings before network activity begins.
#include "port_scanner/validation.hpp"

#include <charconv>
#include <cstdint>
#include <limits>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

namespace port_scanner {

namespace {

// Project policy caps for a single connection attempt and the worker pool.
constexpr std::uint64_t maximum_timeout_ms = 10000;
constexpr std::uint64_t maximum_worker_count = 32;

Result<std::uint64_t> parse_bounded_number(const std::string& text,
                                         std::string_view option,
                                         std::uint64_t maximum){
    std::uint64_t number{};
    const char* end = text.data() + text.size();
    auto conversion = std::from_chars(text.data(), end, number, 10);

    // Full consumption rejects trailing characters as well as partial numbers.
    if(conversion.ec != std::errc{} || conversion.ptr != end){
        return Result<std::uint64_t>::failure(Error{
            ErrorCode::invalid_argument,
            std::string(option) + " requires a decimal integer that fits in uint64_t.",
            std::nullopt
        });
    }

    if(number == 0 || number > maximum){
        return Result<std::uint64_t>::failure(Error{
            ErrorCode::invalid_argument,
            std::string(option) + " must be between 1 and " + std::to_string(maximum) + ".",
            std::nullopt
        });
    }

    return Result<std::uint64_t>::success(number);
}

} // namespace

Result<ScanOptions> validate_options(const CliArguments& arguments){
    ScanOptions options{};

    if(arguments.target_text.empty()){
        return Result<ScanOptions>::failure(Error{
            ErrorCode::invalid_argument,
            "--target requires a nonempty hostname or IP address.", std::nullopt
        });
    }
    options.target_text = arguments.target_text;

    auto first = parse_bounded_number(arguments.first_port_text, "--start",
                                      std::numeric_limits<Port>::max());
    if(!first){
        return Result<ScanOptions>::failure(first.error());
    }

    auto last = parse_bounded_number(arguments.last_port_text, "--end",
                                     std::numeric_limits<Port>::max());
    if(!last){
        return Result<ScanOptions>::failure(last.error());
    }

    // Narrow only after both values have been checked against the Port bounds.
    options.ports.first = static_cast<Port>(first.value());
    options.ports.last = static_cast<Port>(last.value());

    if(!options.ports.is_valid()){
        return Result<ScanOptions>::failure(Error{
            ErrorCode::invalid_argument,
            "--start must be less than or equal to --end.", std::nullopt
        });
    }

    // The engine must recheck total attempts once the endpoint count is known.
    if(options.ports.count() > options.maximum_probe_count){
        return Result<ScanOptions>::failure(Error{
            ErrorCode::resource_limit,
            "The port range exceeds the maximum of "
                + std::to_string(options.maximum_probe_count) + " probe attempts.",
            std::nullopt
        });
    }

    if(!arguments.timeout_ms_text.empty()){
        auto timeout = parse_bounded_number(arguments.timeout_ms_text, "--timeout-ms",
                                            maximum_timeout_ms);
        if(!timeout){
            return Result<ScanOptions>::failure(timeout.error());
        }
        options.timeout = std::chrono::milliseconds{
            static_cast<std::chrono::milliseconds::rep>(timeout.value())
        };
    }

    if(!arguments.worker_count_text.empty()){
        auto workers = parse_bounded_number(arguments.worker_count_text, "--workers",
                                            maximum_worker_count);
        if(!workers){
            return Result<ScanOptions>::failure(workers.error());
        }
        options.worker_count = static_cast<std::size_t>(workers.value());
    }

    return Result<ScanOptions>::success(std::move(options));
}

} // namespace port_scanner
