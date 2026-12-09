## 일반 생성의 문제

``` cpp
void resize(){
    //1. 용량 할당
    T* newArr = new T[capacity];
    
    //2. 값 복사
    for(int i = 0; i < size; i++){
        newArr[i] = arr[i];
    }

    //3. 기존 포인터 삭제 및 변경
    delete[] arr;
    arr = newArr;
}
```

`new T[capacity]` 로 미리 사용하지 않을 공간까지 기본 생성자로 객체를 생성하기에 낭비이고, `T`가 기본 생성자가 존재하지 않는다면 문제가 발생함.
또 이미 생성된 객체에 대해 다시 대입하므로 생성과 대입이 두 번 일어남.

## placement new

``` cpp
void resize(){
    //1. 용량 할당
    T* newArr = static_cast<T*>(operator new(sizeof(T) * capacity));

    //2. 값 복사
    for(int i = 0; i < size; i++){
        new(newArr + i) T(std::move(arr[i])); 
        arr[i].~T();
    }

    //3. 기존 포인터 삭제 및 변경
    operator delete(arr);
    arr = newArr;
}
```
`static_cast<T>(operator new(sizeof(T) * capacity));`에서 생성자로 객체를 만들지 않고 용량만 할당함. `new(newArr + i) T(std::move(arr[i]));`를 통해 실제로 사용하는 데이터만 이동하고, `std::move`로 옮기기에 `string`과 같이 내부에 힙 메모리를 가진 타입도 복사 없이 이동함. `delete[]`가 해제하면서 자동으로 변수들의 소멸자도 호출해주던 부분을 `arr[i].~T();`와 같이 직접 적어줘야 함.
