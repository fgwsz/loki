#ifndef TEST_TYPE_LIST_HPP
#define TEST_TYPE_LIST_HPP

#include"static_test.hpp"
#include"type_list.hpp"

namespace test_type_list{
//简化命名空间
namespace TL=type_list;

//测试type_list定义
TEST_TYPE_VAR(t1,TL::TypeList<bool>);
TEST_TYPE_VAR(t2,TL::TypeList<bool,char>);
TEST_TYPE_VAR(t3,TL::TypeList<bool,char,short>);
TEST_TYPE_VAR(t4,TL::TypeList<bool,char,short,int>);

//测试type_list的::head和::tail
TEST_TYPE_SAME(typename t1::head,bool);
TEST_TYPE_SAME(typename t1::tail,TL::NullType);
TEST_TYPE_SAME(typename t2::head,bool);
TEST_TYPE_SAME(typename t2::tail,TL::TypeList<char>);
TEST_TYPE_SAME(typename t3::head,bool);
TEST_TYPE_SAME(typename t3::tail,TL::TypeList<char,short>);
TEST_TYPE_SAME(typename t4::head,bool);
TEST_TYPE_SAME(typename t4::tail,TL::TypeList<char,short,int>);

//测试Length
TEST_VALUE_EQ(1,TL::length_v<t1>);
TEST_VALUE_EQ(2,TL::length_v<t2>);
TEST_VALUE_EQ(3,TL::length_v<t3>);
TEST_VALUE_EQ(4,TL::length_v<t4>);

//测试TypeAt
TEST_TYPE_SAME(TL::type_at_t<t1,0>,bool);

TEST_TYPE_SAME(TL::type_at_t<t2,0>,bool);
TEST_TYPE_SAME(TL::type_at_t<t2,1>,char);

TEST_TYPE_SAME(TL::type_at_t<t3,0>,bool);
TEST_TYPE_SAME(TL::type_at_t<t3,1>,char);
TEST_TYPE_SAME(TL::type_at_t<t3,2>,short);

TEST_TYPE_SAME(TL::type_at_t<t4,0>,bool);
TEST_TYPE_SAME(TL::type_at_t<t4,1>,char);
TEST_TYPE_SAME(TL::type_at_t<t4,2>,short);
TEST_TYPE_SAME(TL::type_at_t<t4,3>,int);

//测试TypeAtNonStrict
TEST_TYPE_SAME(TL::type_at_non_strict_t<t1,0>,bool);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t1,1>,TL::NullType);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t1,2>,TL::NullType);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t1,3>,TL::NullType);

TEST_TYPE_SAME(TL::type_at_non_strict_t<t2,0>,bool);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t2,1>,char);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t2,2>,TL::NullType);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t2,3>,TL::NullType);

TEST_TYPE_SAME(TL::type_at_non_strict_t<t3,0>,bool);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t3,1>,char);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t3,2>,short);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t3,3>,TL::NullType);

TEST_TYPE_SAME(TL::type_at_non_strict_t<t4,0>,bool);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t4,1>,char);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t4,2>,short);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t4,3>,int);
TEST_TYPE_SAME(TL::type_at_non_strict_t<t4,4>,TL::NullType);

//测试IndexOf
TEST_VALUE_EQ( 0,(TL::index_of_v<t1,bool>));
TEST_VALUE_EQ(-1,(TL::index_of_v<t1,char>));
TEST_VALUE_EQ(-1,(TL::index_of_v<t1,short>));
TEST_VALUE_EQ(-1,(TL::index_of_v<t1,int>));

TEST_VALUE_EQ( 0,(TL::index_of_v<t2,bool>));
TEST_VALUE_EQ( 1,(TL::index_of_v<t2,char>));
TEST_VALUE_EQ(-1,(TL::index_of_v<t2,short>));
TEST_VALUE_EQ(-1,(TL::index_of_v<t2,int>));

TEST_VALUE_EQ( 0,(TL::index_of_v<t3,bool>));
TEST_VALUE_EQ( 1,(TL::index_of_v<t3,char>));
TEST_VALUE_EQ( 2,(TL::index_of_v<t3,short>));
TEST_VALUE_EQ(-1,(TL::index_of_v<t3,int>));

TEST_VALUE_EQ( 0,(TL::index_of_v<t4,bool>));
TEST_VALUE_EQ( 1,(TL::index_of_v<t4,char>));
TEST_VALUE_EQ( 2,(TL::index_of_v<t4,short>));
TEST_VALUE_EQ( 3,(TL::index_of_v<t4,int>));
TEST_VALUE_EQ(-1,(TL::index_of_v<t4,long>));

}//namespace test_type_list

#endif//TEST_TYPE_LIST_HPP
