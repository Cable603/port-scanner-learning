# C++ implementation study notes

## 1. Read the command line

`usage_text(std::string_view program_name)` builds and returns a `std::string` describing the accepted commands. The input borrows the executable name for the duration of the call. The returned string owns its characters. Include both the normal invocation and the help form. Use brackets to mark optional arguments. A trailing newline makes the result convenient to print.

For an executable invoked as `./port_scanner`, one possible display is

```text
Usage: ./port_scanner --target HOST --start PORT --end PORT [--timeout-ms N] [--workers N]
       ./port_scanner --help
```

`run_application` can print the returned text to standard output when the user requests help. For a syntax error it can send a specific diagnostic and the usage text to standard error. Successful help returns exit status zero.

`parse_command_line` starts at argument index one. Each ordinary option consumes a name and a value. Check that the value exists before consuming it. Preserve numeric text for validation. Return either a populated `CliArguments` or an `invalid_argument` error. Trace a complete command, `--help`, a missing value, and a syntactically complete command with an invalid numeric field.

## 2. Validate and classify input

Parse numeric text into a wide type, check full consumption and bounds, then narrow. Ports range from 1 through 65535 inclusive. Preserve the defaults of 500 milliseconds, one worker, and 256 total attempts. Classify the target as an IPv4 literal, IPv6 literal, or hostname and preserve its original spelling.

## 3. Understand the socket interface

A descriptor identifies a kernel resource in the process. A socket address describes an endpoint. Creating a stream socket and establishing a TCP connection are separate operations. Address family, socket type, and protocol select how the kernel interprets the request.

## 4. Resolve the target

Resolution can produce several endpoints. Copy each usable address and its actual length into owned storage, preserve its family and printable text, and ensure its port is zero. Release the resolver list. Resolver errors use their own error codes.

## 5. Own the descriptor

`SocketHandle` owns one descriptor, with -1 representing the empty state. Moving transfers ownership. Destruction and replacement close the old resource. Releasing transfers the cleanup responsibility to the caller. Borrowing the native handle leaves ownership with the wrapper.

## 6. Understand one connection attempt

Use an address copy for the selected port, expressed in network byte order. Nonblocking connection completion requires checking the pending socket error after readiness. A monotonic deadline bounds the wait. Record ordinary outcomes separately from setup failures.

## 7. Coordinate, collect, and report

Start with sequential orchestration. Check the total attempt count after resolution and handle inclusive ranges ending at 65535 without counter wraparound. Collect outcomes in the results object. Write the report to the supplied stream and propagate operation-level errors to the application.

## 8. Understand the bounded queue

Guard queue state and closure with the mutex. Producers wait for space or closure. Consumers wait for work or closure and drain accepted jobs before exiting. Closing wakes both groups. Result collection has its own synchronization needs.

## 9. Build from dependencies

Compile each translation unit to an object and link the objects using the C++ driver. Select C++20 and the project include root. Track header dependencies so incremental builds recompile affected objects. Use thread support flags for the threaded build.
