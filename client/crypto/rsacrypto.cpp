#include "base64.h"
#include "rsacrypto.h"
#include <openssl/rsa.h>
#include <openssl/pem.h>

RsaCrypto::RsaCrypto(QObject *parent)
    : QObject{parent}
{}

RsaCrypto::~RsaCrypto()
{
    if(m_priKey!=NULL)
    {
        EVP_PKEY_free(m_priKey);
    }
    if(m_priKey!=NULL)
    {
        EVP_PKEY_free(m_pubKey);
    }

}

RsaCrypto::RsaCrypto(QByteArray FileName, KeyType type, QObject *parent): QObject{parent}
{
    BIO* bio = BIO_new_file(FileName.data(),"rb");
    assert(bio!=NULL);
    if(type == KeyType::PrivateKey)
    {
        PEM_read_bio_PrivateKey(bio,&m_priKey,NULL,NULL);
    }else
    {
        PEM_read_bio_PUBKEY(bio,&m_pubKey,NULL,NULL);
    }
    BIO_free(bio);
}

void RsaCrypto::parseStringToKey(QByteArray data, KeyType type)
{
    BIO* bio = BIO_new_mem_buf(data.data(), data.size());
    assert(bio!=NULL);
    if(type == KeyType::PrivateKey)
    {
        PEM_read_bio_PrivateKey(bio,&m_priKey,NULL,NULL);
    }else
    {
        PEM_read_bio_PUBKEY(bio,&m_pubKey,NULL,NULL);
    }
    BIO_free(bio);
}

void RsaCrypto::generateRsaKey(KeyBits bits, QByteArray pub, QByteArray pri)
{
    //创建密钥上下文
    EVP_PKEY_CTX * ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_RSA, NULL);
    //初始化
    int ret = EVP_PKEY_keygen_init(ctx);
    assert(ret == 1);
    //指定密钥对长度
    ret = EVP_PKEY_CTX_set_rsa_keygen_bits(ctx, bits);
    assert(ret == 1);
    //生成密钥对 (私钥里面包含公钥)
    ret = EVP_PKEY_keygen(ctx, &m_priKey);
    assert(ret == 1);
    //释放上下文
    EVP_PKEY_CTX_free(ctx);

    //将密钥写入磁盘文件 通过BIO
    //公钥
    BIO *bio = BIO_new_file(pub.data(), "wb");
    ret = PEM_write_bio_PUBKEY(bio,m_priKey);
    assert(ret == 1);
    BIO_flush(bio);
    BIO_free(bio);
    //私钥
    bio = BIO_new_file(pri.data(), "wb");
    ret = PEM_write_bio_PrivateKey(bio,m_priKey,NULL,NULL,0,NULL,NULL);
    assert(ret == 1);
    BIO_flush(bio);
    BIO_free(bio);
}

QByteArray RsaCrypto::pubEncrypto(QByteArray data)
{
    //创建上下文
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new(m_pubKey, NULL);
    assert(ctx != NULL);
    //设置加密和填充
    int ret = EVP_PKEY_encrypt_init(ctx);
    assert(ret == 1);
    //设置填充
    ret = EVP_PKEY_CTX_set_rsa_padding(ctx, RSA_PKCS1_OAEP_PADDING);
    assert(ret == 1);

    //公钥加密
    size_t outLen = 0;
    ret = EVP_PKEY_encrypt(ctx,NULL, &outLen,
                           reinterpret_cast<const unsigned char*>(data.data()), data.size());
    assert(ret == 1);
    unsigned char* out = new unsigned char[outLen];
    ret = EVP_PKEY_encrypt(ctx,out, &outLen,
                           reinterpret_cast<const unsigned char*>(data.data()), data.size());
    assert(ret == 1);

    Base64 base;
    //base64编码
    QByteArray result = base.encode(reinterpret_cast<char*>(out),outLen);

    //释放资源
    delete[]out;
    EVP_PKEY_CTX_free(ctx);
    return result;
}

QByteArray RsaCrypto::priDecrypto(QByteArray data)
{
    //创建上下文
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new(m_priKey, NULL);
    assert(ctx != NULL);
    //设置解密和填充
    int ret = EVP_PKEY_decrypt_init(ctx);
    assert(ret == 1);
    //设置填充
    ret = EVP_PKEY_CTX_set_rsa_padding(ctx, RSA_PKCS1_OAEP_PADDING);
    assert(ret == 1);

    Base64 base;
    data = base.decode(data);

    //私钥解密
    size_t outLen = 0;
    ret = EVP_PKEY_decrypt(ctx,NULL, &outLen,
                           reinterpret_cast<const unsigned char*>(data.data()), data.size());
    assert(ret == 1);
    unsigned char* out = new unsigned char[outLen];
    ret = EVP_PKEY_decrypt(ctx,out, &outLen,
                           reinterpret_cast<const unsigned char*>(data.data()), data.size());  
    assert(ret == 1);
    QByteArray result(reinterpret_cast<char*>(out),outLen);

    //释放资源
    delete[]out;
    EVP_PKEY_CTX_free(ctx);
    return result;
}

QByteArray RsaCrypto::sign(QByteArray data, QCryptographicHash::Algorithm hash)
{
    //计算哈希
    QCryptographicHash h(hash);
    h.addData(data);
    QByteArray temp = h.result();   //二进制

    //创建上下文 私钥签名
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new(m_priKey, NULL);
    assert(ctx != NULL);
    //设置签名和填充
    int ret = EVP_PKEY_sign_init(ctx);
    assert(ret == 1);
    //设置填充
    ret = EVP_PKEY_CTX_set_rsa_padding(ctx, RSA_PKCS1_PSS_PADDING);
    assert(ret == 1);

    //设置哈希算法
    ret = EVP_PKEY_CTX_set_signature_md(ctx, m_hashMethod.value(hash)());
    assert(ret == 1);

    //签名
    size_t outLen = 0;
    ret = EVP_PKEY_sign(ctx,NULL, &outLen,
                           reinterpret_cast<const unsigned char*>(temp.data()), temp.size());
    assert(ret == 1);
    unsigned char* out = new unsigned char[outLen];
    ret = EVP_PKEY_sign(ctx,out, &outLen,
                           reinterpret_cast<const unsigned char*>(temp.data()), temp.size());
    assert(ret == 1);

    Base64 base;
    QByteArray result = base.encode(reinterpret_cast<char*>(out),outLen);

    //释放资源
    delete[]out;
    EVP_PKEY_CTX_free(ctx);
    return result;
}

bool RsaCrypto::verity(QByteArray sign, QByteArray data, QCryptographicHash::Algorithm hash)
{
    //计算哈希
    QCryptographicHash h(hash);
    h.addData(data);
    QByteArray temp = h.result();   //二进制

    //创建上下文 公钥校验
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new(m_pubKey, NULL);
    assert(ctx != NULL);
    //设置校验和填充
    int ret = EVP_PKEY_verify_init(ctx);
    assert(ret == 1);
    //设置填充
    ret = EVP_PKEY_CTX_set_rsa_padding(ctx, RSA_PKCS1_PSS_PADDING);
    assert(ret == 1);

    //设置哈希算法
    ret = EVP_PKEY_CTX_set_signature_md(ctx, m_hashMethod.value(hash)());
    assert(ret == 1);

    Base64 base;
    sign = base.decode(sign);

    //校验
    ret = EVP_PKEY_verify(ctx,reinterpret_cast<const unsigned char*>(sign.data()), sign.size(),
                        reinterpret_cast<const unsigned char*>(temp.data()), temp.size());
    //释放资源
    EVP_PKEY_CTX_free(ctx);
    if(ret == 1)
    {
        return true;
    }
    return false;
}
