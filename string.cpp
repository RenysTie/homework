#pragma once

#include <iostream>
#include <cstring>
#include <algorithm>

class String{
private:
    char* data = nullptr;
    size_t phantom_size = 0;
    size_t size = 0;

public:
    String(const char* str){
        if (str == nullptr){
            data = new char[1];
            data[0] = '\0';
            size = 0;
            phantom_size = 0;
        }
        else{
            size = std::strlen(str);
            phantom_size = size;
            data = new char[size + 1];
            for (size_t i = 0; i < size + 1; i++){
                data[i] = str[i];
            }
        }
    }

    String(size_t n, char c) : data(new char[n + 1]), size(n), phantom_size(n){
        for (size_t i = 0; i < size; i++){
            data[i] = c;
        }
        data[size] = '\0';
    }

    String() : data(new char[1]), size(0), phantom_size(0){
        data[0] = '\0';
    }

    String(const String& str) : data(new char[str.size + 1]), size(str.size), phantom_size(str.size){
        for (size_t i = 0; i <= size; i++){
            data[i] = str.data[i];
        }
    }

    String& operator=(String NEWstd){
        std::swap(data, NEWstd.data);
        std::swap(size, NEWstd.size);
        std::swap(phantom_size, NEWstd.phantom_size);
        return *this;
    }

    ~String(){
        delete[] data;
    }

    char& operator[](size_t i){
        return data[i];
    }
    const char& operator[](size_t i) const{
        return data[i];
    }

    size_t Length() const{
        return size;
    }

    size_t Size() const{
        return size;
    }

    size_t Capacity() const{
        return phantom_size;
    }

    void PushBack(char c){
        if (size == phantom_size){
            size_t more_phantom_size = (phantom_size == 0) ? 1 : phantom_size * 2;
            char* new_data = new char[more_phantom_size + 1];
            for (size_t i = 0; i <= size; i++){
                new_data[i] = data[i];
            }
            delete[] data;
            data = new_data;
            phantom_size = more_phantom_size;
        }
        data[size] = c;
        size++;
        data[size] = '\0';
    }

    void PopBack(){
        if (size > 0){
            size--;
            data[size] = '\0';
        }
    }

    char& Front(){
        return data[0];
    }
    const char& Front() const{
        return data[0];
    }

    char& Back(){
        return data[size - 1];
    }
    const char& Back() const{
        return data[size - 1];
    }

    String& operator+=(char c){
        PushBack(c);
        return *this;
    }

    String& operator+=(const String& str){
        size_t str_size = str.size;
        if (size + str_size > phantom_size){
            size_t more_phantom_size = (phantom_size == 0) ? 1 : phantom_size * 2;
            if (size + str_size > more_phantom_size){
                more_phantom_size = size + str_size;
            }
            char* new_data = new char[more_phantom_size + 1];
            for (size_t i = 0; i <= size; i++){
                new_data[i] = data[i];
            }
            delete[] data;
            data = new_data;
            phantom_size = more_phantom_size;
        }

        for (size_t i = 0; i < str_size; i++){
            data[size + i] = str.data[i];
        }
        size += str_size;
        data[size] = '\0';
        return *this;
    }

    size_t Find(const String& substring) const{
        if (substring.size == 0){
            return 0;
        }
        if (substring.size > size){
            return size;
        }
        for (size_t i = 0; i <= size - substring.size; i++){
            bool flag = true;
            for (size_t j = 0; j < substring.size; j++){
                if (data[i + j] != substring.data[j]){
                    flag = false;
                    break;
                }
            }
            if (flag){
                return i;
            }
        }
        return size;
    }

    size_t Rfind(const String& substring) const{
        if (substring.size == 0){
            return size;
        }
        if (substring.size > size){
            return size;
        }
        for (size_t k = size - substring.size + 1; k > 0; k--){
            size_t i = k - 1;
            bool flag = true;
            for (size_t j = 0; j < substring.size; j++){
                if (data[i + j] != substring.data[j]){
                    flag = false;
                    break;
                }
            }
            if (flag){
                return i;
            }
        }
        return size;
    }

    String Substr(size_t start, size_t count) const{
        if (start >= size){
            return String();
        }
        size_t len = (count < size - start) ? count : (size - start);
        String result;
        for (size_t i = 0; i < len; i++){
            result.PushBack(data[start + i]);
        }
        return result;
    }

    bool Empty() const{
        return size == 0;
    }

    void Clear(){
        size = 0;
        data[0] = '\0';
    }

    void ShrinkToFit(){
        if (phantom_size > size){
            char* new_data = new char[size + 1];
            for (size_t i = 0; i <= size; i++){
                new_data[i] = data[i];
            }
            delete[] data;
            data = new_data;
            phantom_size = size;
        }
    }

    char* Data(){
        return data;
    }
    const char* Data() const{
        return data;
    }
};

bool operator==(const String& s1, const String& s2){
    if (s1.Size() != s2.Size()){
        return false;
    }
    for (size_t i = 0; i < s1.Size(); i++){
        if (s1[i] != s2[i]){
            return false;
        }
    }
    return true;
}

bool operator!=(const String& s1, const String& s2){
    return !(s1 == s2);
}

bool operator<(const String& s1, const String& s2){
    size_t min_size = (s1.Size() < s2.Size()) ? s1.Size() : s2.Size();
    for (size_t i = 0; i < min_size; i++){
        if (s1[i] != s2[i]){
            return s1[i] < s2[i];
        }
    }
    return s1.Size() < s2.Size();
}

bool operator>(const String& s1, const String& s2){
    return s2 < s1;
}

bool operator<=(const String& s1, const String& s2){
    return !(s2 < s1);
}

bool operator>=(const String& s1, const String& s2){
    return !(s1 < s2);
}

String operator+(const String& s1, const String& s2){
    String result = s1;
    result += s2;
    return result;
}

String operator+(const String& s1, char c){
    String result = s1;
    result += c;
    return result;
}

String operator+(char c, const String& s2){
    String result(1, c);
    result += s2;
    return result;
}

std::ostream& operator<<(std::ostream& out, const String& str){
    return out << str.Data();
}

std::istream& operator>>(std::istream& in, String& str){
    str.Clear();
    char ch;
    while (in.get(ch) && (ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r')){}
    if (in){
        str.PushBack(ch);
        while (in.get(ch) && ch != ' ' && ch != '\n' && ch != '\t' && ch != '\r'){
            str.PushBack(ch);
        }
    }
    return in;
}
