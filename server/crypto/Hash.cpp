//
// Created by TingYu on 25-8-23.
//

#include "Hash.h"

#include <cassert>

Hash::Hash(HashType type) {
    m_type = type;
    m_ctx = EVP_MD_CTX_new();
    assert(m_ctx!=NULL);
    int ret = EVP_DigestInit_ex(m_ctx, HashMethod.at(type)(), NULL);
    assert(ret == 1);
}

Hash::~Hash() {
    if (m_ctx!=NULL) {
        EVP_MD_CTX_free(m_ctx);
    }
}

void Hash::addData(string data) {
    addData(data.data(), data.size());
}

void Hash::addData(const char *data, int length) {
    int ret = EVP_DigestUpdate(m_ctx, data, length);
    assert(ret == 1);
}

string Hash::result(Type type) {
    unsigned char md[HashLen.at(m_type)];
    unsigned int len = 0;
    int ret = EVP_DigestFinal_ex(m_ctx, md, &len);
    assert(ret == 1);
    if (type == Type::Hex)
    {
        char temp[len*2];
        for (int i =0;i<len;++i)
        {
            sprintf(&temp[i*2], "%02x", md[i]);
        }
        return string(temp, len*2);
    }
    return string(reinterpret_cast<char*>(md),len);
}
