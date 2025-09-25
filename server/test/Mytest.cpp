//
// Created by TingYu on 25-8-18.
//

#include "Mytest.h"

#include <iostream>
#include <ostream>

#include "Person.pb.h"
#include "Address.pb.h"

void Mytest::test() {
    Person p;
    p.set_id(1234);
    p.add_name();
    p.set_name(0,"曾经");
    p.add_name("也许");
    p.add_name("真的");
    p.set_age(17);
    p.set_sex("man");
    p.mutable_addr()->set_addr("北京");
    p.mutable_addr()->set_num(12);
    p.set_color(Color::Blue);

    //序列化
    std::string output;
    p.SerializeToString(&output);

    //反序列化
    Person pp;
    pp.ParseFromString(output);
    std::cout << p.id() << "," << p.age() << "," <<p.sex() << std::endl;
    std::cout << p.addr().num() << "," << p.addr().addr()  << std::endl;
    int size = p.name_size();
    for (int i=0;i<size;++i) {
        std::cout << p.name(i) << "," ;
    }
    std::cout << std::endl;
    std::cout << pp.color() << std::endl;
}
