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
    Complex();
    Complex(const T1& real);
    Complex(T1&& real);

    Complex(const Complex& rhs);
    Complex(Complex&& rhs) noexcept;
    Complex& operator=(const Complex& rhs);
    Complex& operator=(Complex&& rhs) noexcept;
    virtual ~Complex() noexcept;

    T1 real() const noexcept;
    T2 imaginary() const noexcept;

    void setReal(const T1& real);
    void setReal(T1&& real);
    void setImaginary(const T2& imaginary);
    void setImaginary(T2&& imaginary);

protected:
    std::ostream& print(std::ostream& os, const std::string& prefix = std::string()) const noexcept;

private:
    void assignFrom(const Complex& rhs);
    void assignFrom(Complex&& rhs) noexcept;

    template<typename T, typename... Args>
    static T* allocateMemoryAndInitialize(Args&&... args);

    template<typename T>
    static void clearMemory(T*& pDestinationMemoryLocation) noexcept;

    static void printLocation(const std::source_location& location = std::source_location::current(), bool detailedLocation = false) noexcept;

    static void myHandler();
    static void* operator new(size_t size) noexcept(false);
    static void operator delete(void* pMem) noexcept(false);

private:
    T1* m_pReal{nullptr};
    T2* m_pImaginary{nullptr};
    static inline std::new_handler m_pHandler{nullptr};

    friend std::ostream& operator<< <>(std::ostream& os, const Complex<T1, T2>& rhs);
};

