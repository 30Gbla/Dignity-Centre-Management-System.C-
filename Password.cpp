
#include "Password.h"
#include <windows.h>
#include <bcrypt.h>
#include <string>

static const unsigned long long ITERATIONS = 600000;

// Convert bytes into hexadecimal text
static std::string toHex(const unsigned char* data, size_t length)
{
    const char* digits = "0123456789abcdef";
    std::string result;

    for (size_t i = 0; i < length; i++)
    {
        result += digits[data[i] >> 4];
        result += digits[data[i] & 15];
    }

    return result;
}

// Generate a password hash using PBKDF2
static bool deriveHash(const std::string& password,
                       unsigned char* salt,
                       unsigned char* output)
{
    BCRYPT_ALG_HANDLE algorithm = nullptr;

    NTSTATUS status = BCryptOpenAlgorithmProvider(
        &algorithm,
        BCRYPT_SHA256_ALGORITHM,
        nullptr,
        BCRYPT_ALG_HANDLE_HMAC_FLAG
    );

    if (status != 0)
        return false;

    status = BCryptDeriveKeyPBKDF2(
        algorithm,
        reinterpret_cast<PUCHAR>(
            const_cast<char*>(password.data())),
        static_cast<ULONG>(password.size()),
        salt,
        16,
        ITERATIONS,
        output,
        32,
        0
    );

    BCryptCloseAlgorithmProvider(algorithm, 0);

    return status == 0;
}

// Create a hash with a random salt
std::string hashPassword(const std::string& password)
{
    unsigned char salt[16];
    unsigned char output[32];

    if (BCryptGenRandom(
        nullptr,
        salt,
        sizeof(salt),
        BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0)
    {
        return "";
    }

    if (!deriveHash(password, salt, output))
        return "";

    return "pbkdf2_sha256$600000$" +
           toHex(salt, sizeof(salt)) + "$" +
           toHex(output, sizeof(output));
}

// Verify the password using its stored salt
bool verifyPassword(const std::string& password,
                    const std::string& storedHash)
{
    const std::string prefix = "pbkdf2_sha256$600000$";
    const std::string digits = "0123456789abcdef";

    if (storedHash.compare(0, prefix.size(), prefix) != 0)
        return false;

    if (storedHash.size() != prefix.size() + 97)
        return false;

    if (storedHash[prefix.size() + 32] != '$')
        return false;

    std::string saltText =
        storedHash.substr(prefix.size(), 32);

    std::string expectedHash =
        storedHash.substr(prefix.size() + 33);

    unsigned char salt[16];
    unsigned char output[32];

    for (size_t i = 0; i < 16; i++)
    {
        size_t high = digits.find(saltText[i * 2]);
        size_t low = digits.find(saltText[i * 2 + 1]);

        if (high == std::string::npos ||
            low == std::string::npos)
        {
            return false;
        }

        salt[i] = static_cast<unsigned char>(
            high * 16 + low);
    }

    if (!deriveHash(password, salt, output))
        return false;

    std::string actualHash = toHex(output, sizeof(output));

    unsigned char difference = 0;

    for (size_t i = 0; i < actualHash.size(); i++)
    {
        difference |= actualHash[i] ^ expectedHash[i];
    }

    return difference == 0;
}
