#ifndef RSACRYPTO_H
#define RSACRYPTO_H

#include <QObject>
#include <QCryptographicHash>
#include <openssl/evp.h>
#include <QMap>

class RsaCrypto : public QObject
{
    Q_OBJECT
public:
    enum KeyBits
    {
        BITS_1K = 1024,
        BITS_2K = 2048,
        BITS_3K = 3072,
        BITS_4K = 4096,
    };
    using hashFunc = const EVP_MD* (*)(void);

    enum KeyType{PublicKey,PrivateKey};
    explicit RsaCrypto(QObject *parent = nullptr);
    ~RsaCrypto();

    //构造对象并将文件数据加载到对应的内存中
    explicit RsaCrypto(QByteArray FileName,KeyType type,QObject *parent = nullptr);
    //将密钥字符串解析为对应的密钥
    void parseStringToKey(QByteArray data,KeyType type);

    //生成密钥对
    void generateRsaKey(KeyBits bits,QByteArray pub = "public.pem",QByteArray pri = "private.pem");
    //通过公钥加密
    QByteArray pubEncrypto(QByteArray data);
    //通过私钥解密
    QByteArray priDecrypto(QByteArray data);
    //签名
    QByteArray sign(QByteArray data,QCryptographicHash::Algorithm hash = QCryptographicHash::Sha256);
    //校验(必须与签名时的hash保持一致)
    bool verity(QByteArray sign,QByteArray data,QCryptographicHash::Algorithm hash = QCryptographicHash::Sha256);

signals:
private:
    EVP_PKEY* m_pubKey = NULL;
    EVP_PKEY* m_priKey = NULL;
    const QMap<QCryptographicHash::Algorithm,hashFunc> m_hashMethod ={
        {QCryptographicHash::Md5, EVP_md5},
        {QCryptographicHash::Sha1, EVP_sha1},
        {QCryptographicHash::Sha224, EVP_sha224},
        {QCryptographicHash::Sha256, EVP_sha256},
        {QCryptographicHash::Sha384, EVP_sha384},
        {QCryptographicHash::Sha512, EVP_sha512},
        {QCryptographicHash::Sha3_224, EVP_sha224},
        {QCryptographicHash::Sha3_256, EVP_sha256},
        {QCryptographicHash::Sha3_384, EVP_sha384},
        {QCryptographicHash::Sha3_512, EVP_sha512},
    };
};

#endif // RSACRYPTO_H
