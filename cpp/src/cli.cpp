// Command-line parsing placeholder (Session 12).
//
// This source will implement parse_command_line and usage_text from cli.hpp.
// It owns option names, required/optional argument shape, and help behavior.
// Numeric conversion and port/timeout/worker limits belong to validation.cpp.
//
// Keep parser errors descriptive and return them as Result values. Do not resolve
// hostnames or open sockets from this module.
#include "port_scanner/cli.hpp"

#include <utility>

namespace port_scanner{


std::string usage_text(std::string_view program_name){
    std::string message{"Usage: "};
    message += program_name;
    message += " --target HOST --start PORT --end PORT [--timeout-ms N] [--workers N]\n";
    message += "       ";
    message += program_name;
    message += " --help\n";

    return message;
    
}

Result<CliArguments> parse_command_line(int argc, char* argv[]){
    CliArguments alt{};

    for(int i = 1; i < argc; ++i){
        std::string_view argument{argv[i]};

        if(argument == "--help"){
            if(argc != 2){
                return Result<CliArguments>::failure(Error{
                    ErrorCode::invalid_argument,
                    "Use --help by itself.", std::nullopt
                });
            }
            alt.show_help = true;
            return Result<CliArguments>::success(std::move(alt));
        }

        // Select the field so every option shares the same value checks.
        std::string* field = nullptr;
        if(argument == "--target"){
            field = &alt.target_text;
        }else if(argument == "--start"){
            field = &alt.first_port_text;
        }else if(argument == "--end"){
            field = &alt.last_port_text;
        }else if(argument == "--timeout-ms"){
            field = &alt.timeout_ms_text;
        }else if(argument == "--workers"){
            field = &alt.worker_count_text;
        }else{
            return Result<CliArguments>::failure(Error{
                ErrorCode::invalid_argument,
                "Unknown argument " + std::string(argument), std::nullopt
            });
        }

        if(!field->empty()){
            return Result<CliArguments>::failure(Error{
                ErrorCode::invalid_argument,
                "Duplicate option " + std::string(argument), std::nullopt
            });
        }

        if(i + 1 >= argc){
            return Result<CliArguments>::failure(Error{
                ErrorCode::invalid_argument,
                "Missing value after " + std::string(argument), std::nullopt
            });
        }

        std::string_view value{argv[i + 1]};
        if(value.empty() || value.starts_with("--")){
            return Result<CliArguments>::failure(Error{
                ErrorCode::invalid_argument,
                "Missing value after " + std::string(argument), std::nullopt
            });
        }

        *field = value;
        ++i;
    }

    if(alt.target_text.empty() || alt.first_port_text.empty() || alt.last_port_text.empty()){
        return Result<CliArguments>::failure(Error{
            ErrorCode::invalid_argument,
            "Required options are --target, --start, and --end.", std::nullopt
        });
    }

    return Result<CliArguments>::success(std::move(alt));
}

} // namespace port_scanner