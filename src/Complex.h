#pragma once
#include <source_location>
#include <iostream>

template<typename T1, typename T2>
class Complex;

template<typename T1, typename T2>
std::ostream& operator<<(std::ostream& os, const Complex<T1, T2>& rhs);

template<typename T1, typename T2>
class Complex
{

public:
    Complex(const T1& real, const T2& imaginary);
    Complex(T1&& real, T2&& imaginary);
    Complex(const T1& real, T2&& imaginary);
    Complex(T1&& real, const T2& imaginary);
    Complex(const T1& real);
    Complex(T1&& real);
    Complex();

    Complex(const Complex& rhs);
    Complex(Complex&& rhs) noexcept;
    Complex& operator=(const Complex& rhs);
    Complex& operator=(Complex&& rhs) noexcept;
    virtual ~Complex() noexcept;

    T1 real() const noexcept;
    T2 imaginary() const noexcept;

    void real(const T1& real);
    void real(T1&& real);
    void imaginary(const T2& imaginary);
    void imaginary(T2&& imaginary);

protected:
    virtual std::ostream& print(std::ostream& os, const std::string& prefix = std::string()) const noexcept;
    static void printLocation(const std::source_location& location = std::source_location::current(), bool detailedLocation = false) noexcept;

private:
    struct Data {
        T1 m_Real;
        T2 m_Imaginary;
    };

private:
    void assignFrom(const Complex& rhs);
    void assignFrom(Complex&& rhs) noexcept;

    template<typename... Args>
    static typename Complex<T1, T2>::Data* createData(Args&&... args);
    static typename Complex<T1, T2>::Data* createDataImpl(T1&& real, T2&& imaginary);
    static void destroyData(typename Complex<T1, T2>::Data*& pData) noexcept;


    static void myHandler();
    static void* operator new(size_t size) noexcept(false);
    static void operator delete(void* pMem) noexcept(false);

private:
    Data* m_pData{nullptr};
    static inline std::new_handler m_pHandler{nullptr};

    friend std::ostream& operator<< <>(std::ostream& os, const Complex<T1, T2>& rhs);
};

