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

//공용 함수 =======================================================================
template<typename T>
void swapPtrData(T* ptr1, T* ptr2, int count){  //1. 데이터를 가져올 주소, 2. 데이터를 붙일 주소, 3. 복사할 데이터의 개수
    for(int i = 0; i < count; i++){
        *(ptr2 + i) = *(ptr1 + i);
    }
}

//벡터 구현 =======================================================================
template <typename T>
class Vector{
  public : 
    Vector(){
        cout << Typename<T>::name() << endl;
    
        initialize();
    }

    Vector(const Vector<T>& other){
        initialize();
        
        //기존 멤버 변수 복사
        size = other.size;
        capacity = other.capacity;

        //포인터 멤버의 메모리 복사
        startPtr = static_cast<T*>(operator new(sizeof(T) * capacity));
        for(int i = 0; i < size; i++){
            new (startPtr + i) T(other.startPtr[i]);
        }
    }

    Vector(Vector<T>&& other) noexcept {   //임시 객체가 들어오는 케이스(std::move(), Vector<int>()), 상대가 rvalue이므로 상대의 데이터를 그대로 가져다쓰고, 상대를 비워줌
        initialize();

        //기존 멤버 변수 복사
        size = other.size;
        capacity = other.capacity;

        //포인터 멤버의 메모리 복사
        startPtr = other.startPtr;

        //other 객체의 포인터를 nullptr로 초기화
        other.startPtr = nullptr;
        other.size = 0;
        other.capacity = 0;
    }

    Vector<T>& operator=(const Vector<T>& other){   //복사 대입, 자신의 데이터를 비우고 복사를 수행
        if(this != &other){   //자기 자신을 대입하는 경우를 방지
            for(int i = 0; i < size; i++){
                startPtr[i].~T();
            }
            operator delete(startPtr);

            size = other.size;
            capacity = other.capacity;

            T* newArr = static_cast<T*>(operator new(sizeof(T) * capacity));
            for(int i = 0; i < size; i++){
                new (newArr + i) T(other.startPtr[i]);
            }
            startPtr = newArr;
        }

        return *this;
    }

    Vector<T>& operator=(Vector<T>&& other) noexcept {    //이동 대입, 가져오고 상대는 비움
        if(this != &other){   //자기 자신을 대입하는 경우를 방지
            for(int i = 0; i < size; i++){
                startPtr[i].~T();
            }
            operator delete(startPtr);

            size = other.size;
            capacity = other.capacity;

            startPtr = other.startPtr;

            //other 객체의 포인터를 nullptr로 초기화
            other.startPtr = nullptr;
            other.size = 0;
            other.capacity = 0;
        }

        return *this;
    }
    
    ~Vector(){
        cout << "delete vector" << endl;

        for(int i = 0; i < size; i++){
            startPtr[i].~T();
        }
        operator delete(startPtr);
    }

    void push_back(const T& value){
        if(size == capacity){
            resize();
        }

        new (startPtr + size) T(value);
        size++;
    }

    void push_back(T&& value){
        if(size == capacity){
            resize();
        }
        
        new (startPtr + size) T(std::move(value));
        size++;
    }

    template<typename... Args>
    void emplace_back(Args&&... args){  //생성자를 호출하고 매개변수 args를 전달, 사용자 입장에서 생성자의 매개변수를 정확히 알아야 함.
        if(size >= capacity){
            resize();
        }

        new (startPtr + size) T(std::forward<Args>(args)...);
        size++;
    }

    T pop_back(){
        if(empty()){
            cout << "vector is empty" << endl;
            return T();
        }    
        else{
            T* searchPtr = startPtr + size - 1;
            T value = *searchPtr;
            searchPtr->~T();
            size--;
            return value;
        }
    }

    void clear(){
        for(int i = 0; i < size; i++){
            startPtr[i].~T();
        }
        size = 0;
    }

    void erase(int idx){
        if(idx < 0 || idx >= size){
            cout << "index out of range" << endl;
            return;
        }
        else{
            T* searchPtr = startPtr + idx;
            swapPtrData(searchPtr + 1, searchPtr, size - idx - 1);
            (*(startPtr + size - 1)).~T();
            size--;
        }
    }

    T front() const {
        if(empty()){
            cout << "vector is empty" << endl;
            return T();
        }
        else{
            return *startPtr;
        }
    }

    T back() const {
        if(empty()){
            cout << "vector is empty" << endl;
            return T();
        }
        else{
            return *(startPtr + size - 1);
        }
    }

    T* begin() {
        return startPtr;
    }

    T* end() {
        return startPtr + size;
    }

    const T* begin() const {
        return startPtr;
    }

    const T* end() const {
        return startPtr + size;
    }

    int Count() const {
        return size;
    }

    int Capacity() const {
        return capacity;
    }

    bool empty() const {
        return size == 0;
    }
    
    const T& operator[](int idx) const {    //const Vector<int> v; 와 같은 상황에서 v[0] = 5; 와 같은 상황에서 수정이 되지 않도록 const를 붙임
        return *(startPtr + idx);   //startPtr[idx]와 동일, []의 역할은 포인터 연산을 수행하는 것
    }

    T& operator[](int idx){ //T&를 반환하여 v[0] = 5; 와 같은 상황에서 수정 가능하게 함
        return startPtr[idx];   //위와 동일
    }

    T at(int idx){
        if(idx < 0 || idx >= size){
            cout << "index out of range" << endl;
            return T();
        }
        else{
            return *(startPtr + idx);
        }
    }

    private :
        T* startPtr; //시작 주소를 가리키는 포인터
        int size;   //현재 벡터에 들어있는 원소의 개수
        int capacity;   //현재 벡터가 수용할 수 있는 할당된 공간의 크기

        int startCapacity = 2;
        float growthFactor = 1.5;

        void initialize(){
            startPtr = nullptr;
            size = 0;
            capacity = 0;
        }

        void resize(){
            cout << "execute resize" << endl;

            if(capacity == 0){  //첫 기동
                capacity = startCapacity;
                startPtr = static_cast<T*>(operator new(sizeof(T) * capacity));
            }
            else{
                //capacity를 늘리고 늘린 크기에 맞춰서 재할당, 이후 복사가 필요
                int newCapacity = capacity * growthFactor;
                T* newArr = static_cast<T*>(operator new(sizeof(T) * newCapacity));

                for(int i = 0; i < size; i++){
                    new (newArr + i) T(std::move(*(startPtr + i)));
                    (startPtr+i)->~T(); //기존 객체의 해제자 호출
                }
                operator delete(startPtr);   //기존 메모리 해제, 이미 할당된 메모리는 위의 for문에서 데이터를 이동후에 소멸자를 호출하므로 해제만 해도 됨
                startPtr = newArr;
                capacity = newCapacity;
            }
        }
};

int main(){
    Vector<int> v1 = Vector<int>();

    v1.push_back(10);
    v1.push_back(20);
    v1.push_back(30);

    Vector<int> v2 = std::move(v1);   //v1의 데이터를 v2로 이동, v1은 비워짐

    for(int i : v2){
        cout << i << endl;
    }

    return 0;
}