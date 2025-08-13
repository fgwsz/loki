#ifndef TYPE_LIST_HPP
#define TYPE_LIST_HPP

#include<type_traits>//std::is_same_v

namespace type_list{
//size_t
using size_t=unsigned long long;
//ssize_t
using ssize_t=long long;
//空类型,用于表示TypeList尾部结束标识符(TypeList<X>::tail)
struct NullType{};
//TypeList<X,...>类定义
//TypeList<X,...>::head => X
//TypeList<X,Y,...>::tail => TypeList<Y,...>
//TypeList<X>::tail => NullType
template<typename Head_,typename...Types_>
struct TypeList;
template<typename Head_>
struct TypeList<Head_>{
    using head=Head_;
    using tail=NullType;
};
template<typename Head_,typename Second_,typename...Types_>
struct TypeList<Head_,Second_,Types_...>{
    using head=Head_;
    using tail=TypeList<Second_,Types_...>;
};
//计算TypeList的长度
template<typename TypeList_>
struct Length;
template<typename...Types_>
struct Length<TypeList<Types_...>>{
    static constexpr size_t value=sizeof...(Types_);
};
template<typename TypeList_>
static constexpr size_t length_v=Length<TypeList_>::value;
//从TypeList中得到下标为索引值的类型
//index_越界的时候会引发编译错误
template<typename TypeList_,size_t index_>
struct TypeAt;
template<typename Head_,typename...Types_>
struct TypeAt<TypeList<Head_,Types_...>,0>{
    using type=Head_;
};
template<typename TypeList_,size_t index_>
struct TypeAt{
    using type=typename TypeAt<typename TypeList_::tail,index_-1>::type;
};
template<typename TypeList_,size_t index_>
using type_at_t=typename TypeAt<TypeList_,index_>::type;
//从TypeList中得到下标为索引值的类型
//index_越界的时候返回NullType
template<typename TypeList_,size_t index_>
struct TypeAtNonStrict;
template<size_t index_>
struct TypeAtNonStrict<NullType,index_>{
    using type=NullType;
};
template<typename Head_,typename...Types_>
struct TypeAtNonStrict<TypeList<Head_,Types_...>,0>{
    using type=Head_;
};
template<typename TypeList_,size_t index_>
struct TypeAtNonStrict{
    using type=typename TypeAtNonStrict<typename TypeList_::tail,index_-1>::type;
};
template<typename TypeList_,size_t index_>
using type_at_non_strict_t=typename TypeAtNonStrict<TypeList_,index_>::type;
//查找第一次出现的type在TypeList中对应的下标
//找不到返回-1
template<typename TypeList_,typename Type_>
struct IndexOf;
//template<typename Type_>
//struct IndexOf<NullType,Type_>{
//    enum{value=-1};
//};
//template<typename Type_,typename...Types_>
//struct IndexOf<TypeList<Type_,Types_...>,Type_>{
//    enum{value=0};
//};
//template<typename TypeList_,typename Type_>
//struct IndexOf{
//private:
//    enum{temp=IndexOf<TypeList_::tail,Type_>::value};
//public:
//    enum{value=(temp==-1?-1:(1+temp))};
//};
template<typename Type_,typename...Types_>
struct IndexOf<TypeList<Types_...>,Type_> {
    static constexpr ssize_t value=[]()->ssize_t{
        constexpr bool matches[]={std::is_same_v<Type_,Types_>...};
        for(ssize_t index=0;index<sizeof...(Types_);++index){
            if(matches[index]){
                return index;
            }
        }
        return ssize_t{-1};
    }();
};
template<typename TypeList_,typename Type_>
static constexpr ssize_t index_of_v=IndexOf<TypeList_,Type_>::value;
}//namespace type_list

#endif//TYPE_LIST_HPP
