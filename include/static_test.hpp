#ifndef STATIC_TEST_HPP
#define STATIC_TEST_HPP

#include<type_traits>//std::is_same_v

//定义一个类型别名(类似一个类型变量)
#define TEST_TYPE_VAR(__VAR_NAME__,...) \
    using __VAR_NAME__=__VA_ARGS__ \
//
//测试2个类型是否相同
#define TEST_TYPE_SAME(...) \
    static_assert(std::is_same_v<__VA_ARGS__>) \
//
//测试两个值是否相同
#define TEST_VALUE_EQ(__LHS__,__RHS__) \
    static_assert(__LHS__==__RHS__) \
//

#endif//STATIC_TEST_HPP
