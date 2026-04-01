#include "encryption.h"
#include <gtest/gtest.h>

namespace happy {

TEST(EncryptionTest, EncryptAndDecrypt) {
    // Test encryption and decryption
    std::string plaintext = "Hello, World!";
    std::string key = Encryption::generate_key(32);
    
    Result<std::string> encrypt_result = Encryption::encrypt(plaintext, key);
    EXPECT_TRUE(encrypt_result.is_ok());
    
    std::string encrypted_data = encrypt_result.value.value();
    EXPECT_NE(encrypted_data, plaintext);
    
    Result<std::string> decrypt_result = Encryption::decrypt(encrypted_data, key);
    EXPECT_TRUE(decrypt_result.is_ok());
    
    std::string decrypted_text = decrypt_result.value.value();
    EXPECT_EQ(decrypted_text, plaintext);
}

TEST(EncryptionTest, HashSha256) {
    // Test SHA-256 hashing
    std::string data = "Hello, World!";
    
    Result<std::string> hash_result = Encryption::hash_sha256(data);
    EXPECT_TRUE(hash_result.is_ok());
    
    std::string hash = hash_result.value.value();
    EXPECT_EQ(hash.length(), 64); // SHA-256 produces 64 hex characters
}

TEST(EncryptionTest, GenerateKey) {
    // Test key generation
    std::string key = Encryption::generate_key(32);
    EXPECT_EQ(key.length(), 32);
    
    std::string key2 = Encryption::generate_key(32);
    EXPECT_NE(key, key2); // Generated keys should be different
}

TEST(EncryptionTest, DeriveKey) {
    // Test key derivation
    std::string password = "test_password";
    std::string salt = "test_salt";
    int iterations = 100000;
    
    Result<std::string> derive_result = Encryption::derive_key(password, salt, iterations);
    EXPECT_TRUE(derive_result.is_ok());
    
    std::string derived_key = derive_result.value.value();
    EXPECT_EQ(derived_key.length(), 64); // SHA-256 produces 64 hex characters
    
    // Deriving with the same parameters should produce the same key
    Result<std::string> derive_result2 = Encryption::derive_key(password, salt, iterations);
    EXPECT_TRUE(derive_result2.is_ok());
    EXPECT_EQ(derive_result2.value.value(), derived_key);
}

} // namespace happy

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}