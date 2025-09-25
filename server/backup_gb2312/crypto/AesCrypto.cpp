//
// Created by TingYu on 25-8-23.
//

#include "AesCrypto.h"
#include <openssl/evp.h>
#include <openssl/aes.h>
#include <assert.h>

#include "Hash.h"

AesCrypto::AesCrypto(Algorithm algorithm, std::string key)
{
    switch(algorithm)
    {
    case AES_ECB_128 :
    case AES_CBC_128 :
    case AES_CFB_128 :
    case AES_OFB_128 :
    case AES_CTR_128 :
        assert(key.size() == 16);
        break;
    case AES_ECB_192 :
    case AES_CBC_192 :
    case AES_CFB_192 :
    case AES_OFB_192 :
    case AES_CTR_192 :
        assert(key.size() == 24);
        break;
    case AES_ECB_256 :
    case AES_CBC_256 :
    case AES_CFB_256 :
    case AES_OFB_256 :
    case AES_CTR_256 :
        assert(key.size() == 32);
        break;
    default:
        break;
    }

    m_type = algorithm;
    m_key = key;
}

AesCrypto::~AesCrypto()
{

}

std::string AesCrypto::encrypt(std::string text)
{
    return aesCrypto(text,ENCRYPTO);
}

std::string AesCrypto::decrypt(std::string text)
{
    return aesCrypto(text,DECRYPTO);
}

std::string AesCrypto::aesCrypto(std::string text, CryptoType type)
{
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    assert(ctx);
    unsigned char ivec[AES_BLOCK_SIZE]; //AES分组大小固定16byte
    setIvec(ivec);
    int ret = EVP_CipherInit_ex(ctx, m_algorithm.at(m_type)(),NULL,
                                reinterpret_cast<unsigned char*>(m_key.data()),ivec,type);
    assert(ret);

    //计算存储数据内存
    int len = text.size() + 1;
    if(len % AES_BLOCK_SIZE)
    {
        len = ((len / AES_BLOCK_SIZE) + 1) * AES_BLOCK_SIZE;
    }
    unsigned char* out = new unsigned char[len];
    int outLen = 0,totalLen = 0;
    ret = EVP_CipherUpdate(ctx,out,&outLen,
                           reinterpret_cast<unsigned char*>(text.data()),text.size());
    assert(ret);
    totalLen += outLen;

    ret = EVP_CipherFinal_ex(ctx,out + outLen,&outLen);
    assert(ret);
    totalLen += outLen;

    std::string outText = std::string(reinterpret_cast<const char*>(out),totalLen);

    delete[] out;
    EVP_CIPHER_CTX_free(ctx);
    return outText;
}

void AesCrypto::setIvec(unsigned char *ivec)
{
    Hash hash(HashType::Md5);
    hash.addData(m_key);
    std::string result = hash.result(Hash::Type::Binary);
    for(int i=0;i<AES_BLOCK_SIZE;++i)
    {
        ivec[i] = result.at(i);
    }
}
