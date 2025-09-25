//
// Created by TingYu on 25-8-23.
//

#ifndef RSACRYPTO_H
#define RSACRYPTO_H


#include "Hash.h"
#include <openssl/evp.h>
#include <string>
#include <map>
using namespace std;

class RsaCrypto 
{
public:
    enum KeyBits
    {
        BITS_1K = 1024,
        BITS_2K = 2048,
        BITS_3K = 3072,
        BITS_4K = 4096,
    };

    enum KeyType{PublicKey,PrivateKey};
    explicit RsaCrypto() = default;
    ~RsaCrypto();

    //构造对象并将文件数据加载到对应的内存中
    explicit RsaCrypto(string FileName,KeyType type);
    //将密钥字符串解析为对应的密钥
    void parseStringToKey(string data,KeyType type);

    //生成密钥对
    void generateRsaKey(KeyBits bits,string pub = "public.pem",string pri = "private.pem");
    //通过公钥加密
    string pubEncrypto(string data);
    //通过私钥解密
    string priDecrypto(string data);
    //签名
    string sign(string data,HashType hash = HashType::Sha256);
    //校验(必须与签名时的hash保持一致)
    bool verity(string sign,string data,HashType hash = HashType::Sha256);

    private:
    EVP_PKEY* m_pubKey = NULL;
    EVP_PKEY* m_priKey = NULL;
};


#endif //RSACRYPTO_H
