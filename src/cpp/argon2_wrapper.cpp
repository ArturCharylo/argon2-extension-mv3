// This import may show an error as the compiler will not find emscripten headers locally.
// It is assumed that the build environment is properly set up with Emscripten.
#include <emscripten/bind.h>
#include <string>
#include <vector>
#include <iostream>
#include "argon2.h" // Requires argon2 source code headers

using namespace emscripten;

// Config constants for Master Key generation
const uint32_t HASH_LEN = 32; // 32 bytes = 256 bits
const uint32_t SALTLEN = 16;

struct Argon2Params {
    uint32_t t_cost = 3;        // Iterations
    uint32_t m_cost = 65536;    // Memory usage in KiB (64MB)
    uint32_t parallelism = 1;   // Threads
};

// Wrapper function to be called from JavaScript
std::string generateArgon2idHash(std::string password, std::string salt_str) {
    if (salt_str.length() < SALTLEN) {
        return "Error: Salt too short";
    }

    // Prepare output buffer
    std::vector<uint8_t> hash(HASH_LEN);
    
    Argon2Params params;

    // Convert string inputs to proper types
    const uint8_t* pwd = reinterpret_cast<const uint8_t*>(password.c_str());
    const uint8_t* salt = reinterpret_cast<const uint8_t*>(salt_str.c_str());

    // Perform Argon2id hashing
    int result = argon2id_hash_raw(
        params.t_cost,
        params.m_cost,
        params.parallelism,
        pwd, password.length(),
        salt, salt_str.length(),
        hash.data(), HASH_LEN
    );

    if (result != ARGON2_OK) {
        return "Error: Argon2 failed";
    }

    // Convert raw bytes to Hex string for easier JS handling
    // (You could also return raw Uint8Array using emscripten::val, but hex is simpler for storage)
    std::string hexString;
    const char hexChars[] = "0123456789abcdef";
    for (uint8_t byte : hash) {
        hexString += hexChars[byte >> 4];
        hexString += hexChars[byte & 0x0F];
    }

    return hexString;
}

// Bind the C++ function to JavaScript
EMSCRIPTEN_BINDINGS(my_module) {
    function("generateArgon2idHash", &generateArgon2idHash);
}