// ScanResults ADT implementation placeholder (Sessions 6 and 18).
//
// Implement the operations declared in scan_results.hpp: append outcomes,
// report size/empty state, safely inspect by index, and count connected results.
// Keep the vector private and preserve insertion order for deterministic reports.
//
// Out-of-range indexing should follow the documented std::out_of_range contract.
// This module stores values only; it performs no network work or formatting.
#include "port_scanner/scan_results.hpp"

void add(ProbeResult result){
    results.push_back(result);
}

std::size_t size() const noexcept{
    return results.size();
}

bool empty() const noexcept{
    return results.empty();
}

const ProbeResult& at(std::size_t index) const{
    return results.at(index);
}

std::size_t open_count() const noexcept{
    std::size_t count = 0;
    
    for(const ProbeResult& result : results){
        if(result.status == ProbeStatus::connected)
            ++count;
    }
    
    return count;
}