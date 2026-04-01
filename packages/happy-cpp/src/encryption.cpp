#include "encryption.h"
#include <openssl/evp.h>
#include <openssl/sha.h>
#include <openssl/rand.h>
#include <openssl/kdf.h>
#include <iostream>
#include <vector>
#include <cstring>

namespace happy {

Result<std::string> Encryption::encrypt(const std::string& data, const std::string& key) {
    try {
        // Create encryption context
        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        if (!ctx) {
            return Result<std::string>{std::nullopt, Error{"Failed to create encryption context"}};
        }
        
        // Use AES-256-CBC
        const EVP_CIPHER* cipher = EVP_aes_256_cbc();
        
        // Generate IV
        unsigned char iv[EVP_MAX_IV_LENGTH];
        if (RAND_bytes(iv, EVP_CIPHER_iv_length(cipher)) != 1) {
            EVP_CIPHER_CTX_free(ctx);
            return Result<std::string>{std::nullopt, Error{"Failed to generate IV"}};
        }
        
        // Initialize encryption
        if (EVP_EncryptInit_ex(ctx, cipher, nullptr, reinterpret_cast<const unsigned char*>(key.c_str()), iv) != 1) {
            EVP_CIPHER_CTX_free(ctx);
            return Result<std::string>{std::nullopt, Error{"Failed to initialize encryption"}};
        }
        
        // Encrypt data
        std::vector<unsigned char> ciphertext(data.size() + EVP_CIPHER_block_size(cipher));
        int len;
        if (EVP_EncryptUpdate(ctx, ciphertext.data(), &len, reinterpret_cast<const unsigned char*>(data.c_str()), data.size()) != 1) {
            EVP_CIPHER_CTX_free(ctx);
            return Result<std::string>{std::nullopt, Error{"Failed to encrypt data"}};
        }
        
        // Finalize encryption
        int final_len;
        if (EVP_EncryptFinal_ex(ctx, ciphertext.data() + len, &final_len) != 1) {
            EVP_CIPHER_CTX_free(ctx);
            return Result<std::string>{std::nullopt, Error{"Failed to finalize encryption"}};
        }
        
        // Clean up
        EVP_CIPHER_CTX_free(ctx);
        
        // Combine IV and ciphertext
        std::string result(reinterpret_cast<char*>(iv), EVP_CIPHER_iv_length(cipher));
        result.append(reinterpret_cast<char*>(ciphertext.data()), len + final_len);
        
        return Result<std::string>{result, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<std::string>{std::nullopt, Error{std::string("Encryption error: ") + e.what()}};
    }
}

Result<std::string> Encryption::decrypt(const std::string& encrypted_data, const std::string& key) {
    try {
        // Create decryption context
        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        if (!ctx) {
            return Result<std::string>{std::nullopt, Error{"Failed to create decryption context"}};
        }
        
        // Use AES-256-CBC
        const EVP_CIPHER* cipher = EVP_aes_256_cbc();
        int iv_length = EVP_CIPHER_iv_length(cipher);
        
        // Check if encrypted data is long enough
        if (encrypted_data.size() < iv_length) {
            EVP_CIPHER_CTX_free(ctx);
            return Result<std::string>{std::nullopt, Error{"Invalid encrypted data"}};
        }
        
        // Extract IV and ciphertext
        const unsigned char* iv = reinterpret_cast<const unsigned char*>(encrypted_data.c_str());
        const unsigned char* ciphertext = iv + iv_length;
        int ciphertext_length = encrypted_data.size() - iv_length;
        
        // Initialize decryption
        if (EVP_DecryptInit_ex(ctx, cipher, nullptr, reinterpret_cast<const unsigned char*>(key.c_str()), iv) != 1) {
            EVP_CIPHER_CTX_free(ctx);
            return Result<std::string>{std::nullopt, Error{"Failed to initialize decryption"}};
        }
        
        // Decrypt data
        std::vector<unsigned char> plaintext(ciphertext_length);
        int len;
        if (EVP_DecryptUpdate(ctx, plaintext.data(), &len, ciphertext, ciphertext_length) != 1) {
            EVP_CIPHER_CTX_free(ctx);
            return Result<std::string>{std::nullopt, Error{"Failed to decrypt data"}};
        }
        
        // Finalize decryption
        int final_len;
        if (EVP_DecryptFinal_ex(ctx, plaintext.data() + len, &final_len) != 1) {
            EVP_CIPHER_CTX_free(ctx);
            return Result<std::string>{std::nullopt, Error{"Failed to finalize decryption"}};
        }
        
        // Clean up
        EVP_CIPHER_CTX_free(ctx);
        
        // Create result string
        std::string result(reinterpret_cast<char*>(plaintext.data()), len + final_len);
        
        return Result<std::string>{result, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<std::string>{std::nullopt, Error{std::string("Decryption error: ") + e.what()}};
    }
}

Result<std::string> Encryption::hash_sha256(const std::string& data) {
    try {
        unsigned char hash[SHA256_DIGEST_LENGTH];
        SHA256(reinterpret_cast<const unsigned char*>(data.c_str()), data.size(), hash);
        
        // Convert to hex string
        std::string result;
        for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
            char hex[3];
            sprintf(hex, "%02x", hash[i]);
            result += hex;
        }
        
        return Result<std::string>{result, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<std::string>{std::nullopt, Error{std::string("Hashing error: ") + e.what()}};
    }
}

std::string Encryption::generate_key(int length) {
    std::vector<unsigned char> key(length);
    RAND_bytes(key.data(), length);
    
    // Convert to base64-like string
    const char* base64_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string result;
    
    for (int i = 0; i < length; i += 3) {
        int val = (key[i] << 16) | (i + 1 < length ? key[i + 1] << 8 : 0) | (i + 2 < length ? key[i + 2] : 0);
        
        result += base64_chars[(val >> 18) & 0x3F];
        result += base64_chars[(val >> 12) & 0x3F];
        result += (i + 1 < length) ? base64_chars[(val >> 6) & 0x3F] : '=';
        result += (i + 2 < length) ? base64_chars[val & 0x3F] : '=';
    }
    
    return result.substr(0, length);
}

Result<std::string> Encryption::derive_key(const std::string& password, const std::string& salt, int iterations) {
    try {
        std::vector<unsigned char> derived_key(32); // 256 bits
        
        if (PKCS5_PBKDF2_HMAC(password.c_str(), password.size(), 
                              reinterpret_cast<const unsigned char*>(salt.c_str()), salt.size(),
                              iterations, EVP_sha256(), 
                              derived_key.size(), derived_key.data()) != 1) {
            return Result<std::string>{std::nullopt, Error{"Failed to derive key"}};
        }
        
        // Convert to hex string
        std::string result;
        for (int i = 0; i < derived_key.size(); i++) {
            char hex[3];
            sprintf(hex, "%02x", derived_key[i]);
            result += hex;
        }
        
        return Result<std::string>{result, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<std::string>{std::nullopt, Error{std::string("Key derivation error: ") + e.what()}};
    }
}

} // namespace happy