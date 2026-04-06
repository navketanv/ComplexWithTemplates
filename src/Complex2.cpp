#include "Complex.h"
#include<sstream>

template<typename T1, typename T2>
Complex<T1, T2>::Complex(const T1& real, const T2& imaginary)
    : m_pReal(allocateMemoryAndInitialize<T1>(real))
    , m_pImaginary(allocateMemoryAndInitialize<T2>(imaginary))
{
    printLocation();
    std::cout << "2-arg l-value : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(T1&& real, T2&& imaginary)
    : m_pReal(allocateMemoryAndInitialize<T1>(std::forward<T1>(real)))
    , m_pImaginary(allocateMemoryAndInitialize<T2>(std::forward<T2>(imaginary)))
{
    printLocation();
    std::cout << "2-arg r-value : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(const T1& real, T2&& imaginary)
    : m_pReal(allocateMemoryAndInitialize<T1>(real))
    , m_pImaginary(allocateMemoryAndInitialize<T2>(std::forward<T2>(imaginary)))
{
    printLocation();
    std::cout << "2-arg real-l, imaginary-r : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(T1&& real, const T2& imaginary)
    : m_pReal(allocateMemoryAndInitialize<T1>(std::forward<T1>(real)))
    , m_pImaginary(allocateMemoryAndInitialize<T2>(imaginary))
{
    printLocation();
    std::cout << "2-arg real-r, imaginary-l : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::Complex()
    : Complex(T1{}, T2{}) {}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(const T1& real)
    : Complex(real, T2{}) {}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(T1&& real)
    : Complex(std::forward<T1>(real), T2{}) {}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(const Complex& rhs)
    : m_pReal((rhs.m_pReal != nullptr) ? allocateMemoryAndInitialize<T1>(*rhs.m_pReal) : nullptr)
    , m_pImaginary((rhs.m_pImaginary != nullptr) ? allocateMemoryAndInitialize<T2>(*rhs.m_pImaginary) : nullptr)
{
    printLocation();
    std::cout << "Copy Constructor Complex : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(Complex&& rhs) noexcept
    : m_pReal(rhs.m_pReal)
    , m_pImaginary(rhs.m_pImaginary)
{
    rhs.m_pReal = nullptr;
    rhs.m_pImaginary = nullptr;
    printLocation();
    std::cout << "Move Constructor Complex : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>& Complex<T1, T2>::operator=(const Complex& rhs)  {
    if (this != &rhs) {
        assignFrom(rhs);
        printLocation();
    }
    std::cout << "Copy Assignment Operator Complex : " << *this;
    return *this;
}

template<typename T1, typename T2>
Complex<T1, T2>& Complex<T1, T2>::operator=(Complex&& rhs) noexcept {
    if (this != &rhs) {
        assignFrom(std::move(rhs));
        printLocation();
    }
    std::cout << "Move Assignment Operator Complex : " << *this;
    return *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::~Complex() noexcept {
    printLocation();
    if ((m_pReal != nullptr) && (m_pImaginary != nullptr)) {
        std::cout << "Destructor Complex : " << *this;
    }
    clearMemory<T1>(m_pReal);
    clearMemory<T2>(m_pImaginary);
}

template<typename T1, typename T2>
T1 Complex<T1, T2>::real() const noexcept {
    if (m_pReal != nullptr) {
        return *m_pReal;
    }
    return T1{};
}

template<typename T1, typename T2>
T2 Complex<T1, T2>::imaginary() const noexcept {
    if (m_pImaginary != nullptr) {
        return *m_pImaginary;
    }
    return T2{};
}

template<typename T1, typename T2>
void Complex<T1, T2>::setReal(const T1& real)  {
    printLocation();
    if (!m_pReal) {
        m_pReal = allocateMemoryAndInitialize<T1>(real);
        m_pImaginary = allocateMemoryAndInitialize<T2>(T2{});
    } else {
        *m_pReal = real;
    }
}

template<typename T1, typename T2>
void Complex<T1, T2>::setReal(T1&& real)  {
    printLocation();
    if (!m_pReal) {
        m_pReal = allocateMemoryAndInitialize<T1>(std::forward<T1>(real));
        m_pImaginary = allocateMemoryAndInitialize<T2>(T2{});
    } else {
        *m_pReal = real;
    }
}

template<typename T1, typename T2>
void Complex<T1, T2>::setImaginary(const T2& imaginary)  {
    printLocation();
    if (!m_pImaginary) {
        m_pImaginary = allocateMemoryAndInitialize<T2>(imaginary);
        m_pReal = allocateMemoryAndInitialize<T1>(T1{});
    } else {
        *m_pImaginary = imaginary;
    }
}

template<typename T1, typename T2>
void Complex<T1, T2>::setImaginary(T2&& imaginary)  {
    printLocation();
    if (!m_pImaginary) {
        m_pImaginary = allocateMemoryAndInitialize<T2>(std::forward<T2>(imaginary));
        m_pReal = allocateMemoryAndInitialize<T1>(T1{});
    } else {
        *m_pImaginary = imaginary;
    }
}

template<typename T1, typename T2>
std::ostream& Complex<T1, T2>::print(std::ostream& os, const std::string& prefix) const noexcept {
    using std::abs;
    char plus = (imaginary() < 0) ? '-' : '+';
    os << prefix << std::string("Complex Number is : ") << real() << plus << abs(imaginary()) << std::string("i\n");
    return os;
}

template<typename T1, typename T2>
void Complex<T1, T2>::assignFrom(const Complex& rhs) {
    T1* pReal = nullptr;
    T2* pImaginary = nullptr;

    try {
        if (rhs.m_pReal != nullptr) {
            pReal = allocateMemoryAndInitialize<T1>(*rhs.m_pReal);
        }

        if (rhs.m_pImaginary != nullptr) {
            pImaginary = allocateMemoryAndInitialize<T2>(*rhs.m_pImaginary);
        }
    } catch (const std::bad_alloc& e) {
        clearMemory<T1>(m_pReal);
        clearMemory<T2>(m_pImaginary);
        std::cerr << e.what() << '\n';
        throw;
    } catch(...) {
        clearMemory<T1>(m_pReal);
        clearMemory<T2>(m_pImaginary);
        std::exception_ptr ptr = std::current_exception();
        std::rethrow_exception(ptr);
    }

    clearMemory<T1>(m_pReal);
    clearMemory<T2>(m_pImaginary);
    m_pReal = pReal;
    m_pImaginary = pImaginary;
}

template<typename T1, typename T2>
void Complex<T1, T2>::assignFrom(Complex&& rhs) noexcept {
    clearMemory<T1>(m_pReal);
    m_pReal = rhs.m_pReal;
    rhs.m_pReal = nullptr;

    clearMemory<T2>(m_pImaginary);
    m_pImaginary = rhs.m_pImaginary;
    rhs.m_pImaginary = nullptr;
}

template<typename T1, typename T2>
template<typename T, typename... Args>
T* Complex<T1, T2>::allocateMemoryAndInitialize(Args&&... args) {
    T* pTempValue = nullptr;
    try {
        pTempValue = new T(std::forward<Args>(args)...);
        printLocation();
    } catch(const std::bad_alloc& e) {
        std::cerr << "Allocation Failed, Reason : " << e.what() << '\n';
        throw;
    } catch(...) {
        std::exception_ptr ptr = std::current_exception();
        std::cerr << "Unknown Exception Thrown During Allocation\n";
        std::rethrow_exception(ptr);
    }
    return pTempValue;
}

template<typename T1, typename T2>
template<typename T>
void Complex<T1, T2>::clearMemory(T*& pDestinationMemoryLocation) noexcept {
    printLocation();
    if (pDestinationMemoryLocation != nullptr) {
        delete pDestinationMemoryLocation;
        pDestinationMemoryLocation = nullptr;
    }
}

template<typename T1, typename T2>
void Complex<T1, T2>::printLocation(const std::source_location& location, bool detailedLocation) noexcept {
    std::stringstream str;
    if (detailedLocation) {
        str << location.file_name() << ':'
            << location.line() << " = "
            << location.function_name() << '\n';
    } else {
        str << location.function_name() << '\n';
    }
    std::puts(str.str().c_str());
}

template<typename T1, typename T2>
std::ostream& operator<<(std::ostream& os, const Complex<T1, T2>& rhs) {
    return rhs.print(os);
}

template<typename T1, typename T2>
void Complex<T1, T2>::myHandler() {
    std::cout << "Failed To Allocate Memory For The Instance of Class Complex<T1, T2>\n";
    std::set_new_handler(m_pHandler);
    throw std::bad_alloc();
}

template<typename T1, typename T2>
void* Complex<T1, T2>::operator new(size_t size) noexcept(false) {
    std::cout << "Overloaded Operator New Called To Create Instance of Class Complex<T1, T2>\n";
    while (true) {
        void* pMem = malloc(size);
        if (pMem != nullptr) {
            return pMem;
        }

        m_pHandler = std::set_new_handler(myHandler);
        if (m_pHandler != nullptr) {
            (*m_pHandler)();
        } else {
            std::set_new_handler(m_pHandler);
            throw std::bad_alloc();
        }
    }
}

template<typename T1, typename T2>
void Complex<T1, T2>::operator delete(void* pMem) noexcept(false) {
    std::cout << "Overloaded Operator Delete Called To Delete Instance of Class Complex<T1, T2>\n";
    if (pMem != nullptr) {
        free(pMem);
    }
}

template class Complex<int, int>;
template class Complex<int, double>;
template class Complex<double, double>;
template class Complex<double, int>;
