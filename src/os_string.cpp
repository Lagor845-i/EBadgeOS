// elf_string_api.cpp

#include "os_string.h"
#include <stdlib.h>

struct HostString {
    char* data;
    unsigned int length;
    unsigned int capacity;
};

extern "C" void* elf_string_create() {
    HostString* string =
        static_cast<HostString*>(malloc(sizeof(HostString)));

    if (string == nullptr) {
        return nullptr;
    }

    string->capacity = 32;
    string->length = 0;
    string->data =
        static_cast<char*>(malloc(string->capacity));

    if (string->data == nullptr) {
        free(string);
        return nullptr;
    }

    string->data[0] = '\0';
    return string;
}

extern "C" void elf_string_destroy(void* handle) {
    HostString* string =
        static_cast<HostString*>(handle);

    if (string == nullptr) {
        return;
    }

    free(string->data);
    free(string);
}

extern "C" int elf_string_assign(void* handle, const char* text) {
    HostString* string =
        static_cast<HostString*>(handle);

    if (string == nullptr || text == nullptr) {
        return -1;
    }

    unsigned int length = 0;

    while (text[length] != '\0') {
        ++length;
    }

    if (length + 1 > string->capacity) {
        char* new_data =
            static_cast<char*>(realloc(string->data, length + 1));

        if (new_data == nullptr) {
            return -2;
        }

        string->data = new_data;
        string->capacity = length + 1;
    }

    for (unsigned int i = 0; i < length; ++i) {
        string->data[i] = text[i];
    }

    string->data[length] = '\0';
    string->length = length;

    return 0;
}

extern "C" const char* elf_string_data(const void* handle) {
    const HostString* string =
        static_cast<const HostString*>(handle);

    if (string == nullptr || string->data == nullptr) {
        return "";
    }

    return string->data;
}

extern "C" int elf_string_append(void* handle, const char* text) {
    HostString* string =
        static_cast<HostString*>(handle);

    if (string == nullptr || text == nullptr) {
        return -1;
    }

    unsigned int added_length = 0;

    while (text[added_length] != '\0') {
        ++added_length;
    }

    unsigned int new_length =
        string->length + added_length;

    if (new_length + 1 > string->capacity) {
        char* new_data =
            static_cast<char*>(realloc(string->data, new_length + 1));

        if (new_data == nullptr) {
            return -2;
        }

        string->data = new_data;
        string->capacity = new_length + 1;
    }

    for (unsigned int i = 0; i < added_length; ++i) {
        string->data[string->length + i] = text[i];
    }

    string->length = new_length;
    string->data[string->length] = '\0';

    return 0;
}

string::string():handle(elf_string_create()) {}

string::string(const char* text):handle(elf_string_create()) {
    elf_string_assign(handle, text);
}

string::string(const string& other):handle(elf_string_create()) {
    elf_string_assign(handle, elf_string_data(other.handle));
}

string::~string() {
    elf_string_destroy(handle);
}

string& string::operator=(const char* text) {
    elf_string_assign(handle, text);
    return *this;
}

string& string::operator=(const string& other) {
    if (this != &other) {
        elf_string_assign(handle, elf_string_data(other.handle));
    }
    return *this;
}

string& string::operator+=(const string& other) {
    elf_string_append(handle, other.c_str());
    return *this;
}

string& string::operator+=(const char* text) {
    elf_string_append(handle, text);
    return *this;
}

string operator+(const string& left, const string& right) {
    string result(left);
    result += right;
    return result;
}

string operator+(const string& left, const char* right) {
    string result(left);
    result += right;
    return result;
}

string operator+(const char* left, const string& right) {
    string result(left);
    result += right;
    return result;
}

const char* string::c_str() const {
    return elf_string_data(handle);
}

string::operator const char*() const {
    return c_str();
}