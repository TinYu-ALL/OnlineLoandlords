#include "cards.h"
#include "login.h"

#include <QApplication>
#include <QFile>
#include <QResource>

//test
#include <QByteArray>
#include <QDebug>
#include "aescrypto.h"
#include "rsacrypto.h"


void test()
{
    AesCrypto aes(AesCrypto::AES_CTR_128,"1234567890123456");
    QByteArray text = aes.encrypt("我非要锈了的皇冠还不肯摘，在悲伤明显前举杯离散，为何亏欠的人特别勇敢，"
                                   "我撑到你的恨开始无限扩散，该流的泪才刚刚流一半，别有关就两断，"
                                   "故事已经说完懒得圆满");
    text = aes.decrypt(text);
    qDebug()<<text.data();

    //生成密钥对
    RsaCrypto rsa;
    rsa.generateRsaKey(RsaCrypto::BITS_2K);

    //公钥 加密
    RsaCrypto rsa1("public.pem",RsaCrypto::PublicKey);
    QByteArray temp = "别在雨里对阵用可乐拉环陪你的人";
    //可加密的最大数据长度 = bits/8 - 11; 11是填充字节数
    temp = rsa1.pubEncrypto(temp);
    qDebug()<<"公钥加密后的base64："<<temp;

    //私钥 解密
    RsaCrypto rsa2("private.pem",RsaCrypto::PrivateKey);
    temp = rsa2.priDecrypto(temp);
    qDebug()<<temp.data();

    //私钥签名 因为hash，所以没有数据长度限制
    temp = rsa2.sign(text);
    qDebug()<<"私钥签名后的base64："<<temp;

    //公钥校验
    bool flag = rsa1.verity(temp,text);
    qDebug()<<"flag = " << flag;
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    qRegisterMetaType<Cards>("Cards&");
    qRegisterMetaType<Cards>("Cards");
    // QResource::registerResource("./resource.rcc");
    //加载资源文件 -- 必须UTF8
    QFile file(":/conf/style.qss");
    file.open(QFile::ReadOnly);
    QByteArray all = file.readAll();
    a.setStyleSheet(all);
    file.close();

    Login w;
    if(w.exec() == QDialog::Accepted)
    {
        // test();
        return a.exec();
    }
}
