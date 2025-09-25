#ifndef AESCRYPTO_H
#define AESCRYPTO_H

#include <QObject>
#include <openssl/evp.h>
#include <QMap>
#include <QCryptographicHash>

class AesCrypto:public QObject
{
    Q_OBJECT
public:
    enum Algorithm{
        //16byte
        AES_ECB_128,
        AES_CBC_128,
        AES_CFB_128,
        AES_OFB_128,
        AES_CTR_128,
        //24byte
        AES_ECB_192,
        AES_CBC_192,
        AES_CFB_192,
        AES_OFB_192,
        AES_CTR_192,
        //32byte
        AES_ECB_256,
        AES_CBC_256,
        AES_CFB_256,
        AES_OFB_256,
        AES_CTR_256,
    };
    using algorithmFunc = const EVP_CIPHER* (*)(void);

    //加解密 解密0，加密1
    enum CryptoType{DECRYPTO,ENCRYPTO};
    //与algorithm匹配的key密钥
    AesCrypto(Algorithm algorithm,QByteArray key,QObject* parent = nullptr);
    ~AesCrypto();

    //加密
    QByteArray encrypt(QByteArray text);
    //解密
    QByteArray decrypt(QByteArray text);
private:
    QByteArray aesCrypto(QByteArray text,CryptoType type);
    //通过key来进行哈希计算
    void setIvec(unsigned char* ivec);
    const QMap<Algorithm,algorithmFunc> m_algorithm ={
        {AES_ECB_128,EVP_aes_128_ecb},
        {AES_CBC_128,EVP_aes_128_cbc},
        {AES_CFB_128,EVP_aes_128_cfb128},
        {AES_OFB_128,EVP_aes_128_ofb},
        {AES_CTR_128,EVP_aes_128_ctr},

        {AES_ECB_192,EVP_aes_192_ecb},
        {AES_CBC_192,EVP_aes_192_cbc},
        {AES_CFB_192,EVP_aes_192_cfb128},
        {AES_OFB_192,EVP_aes_192_ofb},
        {AES_CTR_192,EVP_aes_192_ctr},

        {AES_ECB_256,EVP_aes_256_ecb},
        {AES_CBC_256,EVP_aes_256_cbc},
        {AES_CFB_256,EVP_aes_256_cfb128},
        {AES_OFB_256,EVP_aes_256_ofb},
        {AES_CTR_256,EVP_aes_256_ctr},
    };
private:
    //算法类型
    Algorithm m_type;
    //密钥
    QByteArray m_key;
};

#endif
