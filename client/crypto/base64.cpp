#include "base64.h"
#include <openssl/evp.h>
#include <openssl/bio.h>
#include <openssl/buffer.h>

Base64::Base64(QObject *parent)
    : QObject{parent}
{}

QByteArray Base64::encode(QByteArray data)
{
    return encode(data.data(), data.size());
}

QByteArray Base64::encode(const char *data, int len)
{
    //创建对象
    BIO* bio = BIO_new(BIO_f_base64());
    BIO* mem = BIO_new(BIO_s_mem());
    //建立链
    BIO_push(bio, mem);
    //编码
    BIO_write(bio, data, len);
    BIO_flush(bio);
    //读取数据
    BUF_MEM* p;
    BIO_get_mem_ptr(mem, &p);
    QByteArray out(p->data, p->length);
    //释放资源
    BIO_free_all(bio);
    return out;
}

QByteArray Base64::decode(QByteArray data)
{
    return decode(data.data(), data.size());
}

QByteArray Base64::decode(const char *data, int len)
{
    //创建对象
    BIO* bio = BIO_new(BIO_f_base64());
    BIO* mem = BIO_new_mem_buf(data, len);
    //建立链
    BIO_push(bio, mem);

    //读取数据
    char* out = new char[len];
    int ret = BIO_read(bio, out, len);

    QByteArray result(out, ret);
    //释放资源
    BIO_free_all(bio);
    delete[]out;
    return result;
}
