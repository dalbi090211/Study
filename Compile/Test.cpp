#include <iostream>
#include <string>
#include <type_traits>

using namespace std;

template <typename T>
struct Typename{
    static const char* name(){
        return "unknown";
    }
};

//템플릿 특수화
template <>
struct Typename<int>{
    static const char* name(){
        return "int";
    }
};

template <>
struct Typename<double>{
    static const char* name(){
        return "double";
    }
};

template <>
struct Typename<string>{
    static const char* name(){
        return "string";
    }
};

template <>
struct Typename<float>{
    static const char* name(){
        return "float";
    }
};

//템플릿 특수화를 하나의 함수로 묶은 버전
template <typename T>
const char* getTypeName(){
    if(std::is_same<T, int>::value){
        return "int";
    } else if(std::is_same<T, double>::value){
        return "double";
    } else if(std::is_same<T, string>::value){
        return "string";
    } else if(std::is_same<T, float>::value){
        return "float";
    }
    else {
        return "unknown";
    }
}

template <typename T>
class Vector{
  public : 
    Vector(){
        cout << Typename<T>::name() << endl;
    
        initialize();
    }
    
    ~Vector(){
        cout << "delete vector" << endl;

        delete[] startPtr;
    }

    void push_back(T value){
        if(size == 0 || size == capacity){
            resize();
        }
        else{
            movePtr++;
            *movePtr = value;
        }
    }

    private :
        T* startPtr; //시작 주소를 가리키는 포인터
        T* movePtr; //현재 위치를 가리키는 포인터
        int size;   //현재 벡터에 들어있는 원소의 개수
        int capacity;   //현재 벡터가 수용할 수 있는 할당된 공간의 크기

        int startCapacity = 10;
        float growthFactor = 1.5;

        void initialize(){
            startPtr = nullptr;
            movePtr = nullptr;
            size = 0;
            capacity = 0;
        }

        void resize(){
            if(capacity == 0){  //첫 기동
                capacity = startCapacity;
                startPtr = new T[capacity];
                movePtr = startPtr;
            }
            else{
                //capacity를 늘리고 늘린 크기에 맞춰서 재할당, 이후 복사가 필요
                int newCapacity = capacity * growthFactor;
                T* newArr = new T[newCapacity];
                for(int i = 0; i < size; i++){
                    newArr[i] = startPtr[i];
                }
                delete[] startPtr;
                startPtr = newArr;
                movePtr = startPtr + size;
                capacity = newCapacity;
            }
        }
};

int main(){
    Vector<int> v = Vector<int>();
    return 0;
}