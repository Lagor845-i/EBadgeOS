#pragma once

extern "C" {

    void* elf_string_create();
    void elf_string_destroy(void* handle);

    int elf_string_assign(void* handle, const char* text);
    int elf_string_append(void* handle, const char* text);
    
    const char* elf_string_data(const void* handle);

}

class string {
    public:
        string();
        string(const char* text);
        string(const string& other);

        string& operator=(const char* text);
        string& operator=(const string& other);

        string& operator+=(const string& other);
        string& operator+=(const char* text);

        friend string operator+(const string& left, const string& right);
        friend string operator+(const string& left, const char* right);
        friend string operator+(const char* left, const string& right);

        const char* c_str() const;
        operator const char*() const;

        ~string();
        
    private:
        void* handle;
};