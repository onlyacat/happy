#ifndef HAPPY_ENCRYPTION_H
#define HAPPY_ENCRYPTION_H

#include "types.h"
#include <string>

namespace happy {

class Encryption {
public:
    /**
     * Encrypt data
     * @param data Data to encrypt
     * @param key Encryption key
     * @return Result with encrypted data or error
     */
    static Result<std::string> encrypt(const std::string& data, const std::string& key);
    
    /**
     * Decrypt data
     * @param encrypted_data Encrypted data
     * @param key Encryption key
     * @return Result with decrypted data or error
     */
    static Result<std::string> decrypt(const std::string& encrypted_data, const std::string& key);
    
    /**
     * Hash data using SHA-256
     * @param data Data to hash
     * @return Result with hashed data or error
     */
    static Result<std::string> hash_sha256(const std::string& data);
    
    /**
     * Generate random key
     * @param length Key length
     * @return Generated key
     */
    static std::string generate_key(int length = 32);
    
    /**
     * Derive key from password
     * @param password Password
     * @param salt Salt
     * @param iterations Number of iterations
     * @return Result with derived key or error
     */
    static Result<std::string> derive_key(const std::string& password, const std::string& salt, int iterations = 100000);
};

} // namespace happy

#endif // HAPPY_ENCRYPTION_H