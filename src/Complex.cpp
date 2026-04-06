#include "Complex.h"
#include <sstream>
#include "Memory/NewHandlerGuard.h"

template<typename T1, typename T2>
Complex<T1, T2>::Complex(const T1& real, const T2& imaginary)
    : m_pData(createData(T1(real), T2(imaginary)))
{
    printLocation();
    std::cout << "2-arg l-value : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(T1&& real, T2&& imaginary)
    : m_pData(createData(std::move(real), std::move(imaginary)))
{
    printLocation();
    std::cout << "2-arg r-value : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(const T1& real, T2&& imaginary)
    : m_pData(createData(T1(real), std::move(imaginary)))
{
    printLocation();
    std::cout << "2-arg real-l, imaginary-r : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(T1&& real, const T2& imaginary)
    : m_pData(createData(std::move(real), T2(imaginary)))
{
    printLocation();
    std::cout << "2-arg real-r, imaginary-l : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(const T1& real)
    : Complex(real, T2{}) {}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(T1&& real)
    : Complex(std::forward<T1>(real), T2{}) {}

template<typename T1, typename T2>
Complex<T1, T2>::Complex()
    : Complex(T1{}, T2{}) {}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(const Complex<T1, T2>& rhs)
    : m_pData((rhs.m_pData != nullptr) ? createData(T1(rhs.m_pData->m_Real), T2(rhs.m_pData->m_Imaginary)) : nullptr)
{
    printLocation();
    std::cout << "Copy Constructor Complex : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::Complex(Complex<T1, T2>&& rhs) noexcept
    : m_pData(rhs.m_pData)
{
    rhs.m_pData = nullptr;
    printLocation();
    std::cout << "Move Constructor Complex : " << *this;
}

template<typename T1, typename T2>
Complex<T1, T2>& Complex<T1, T2>::operator=(const Complex<T1, T2>& rhs)  {
    if (this != &rhs) {
        assignFrom(rhs);
    }
    printLocation();
    std::cout << "Copy Assignment Operator Complex : " << *this;
    return *this;
}

template<typename T1, typename T2>
Complex<T1, T2>& Complex<T1, T2>::operator=(Complex<T1, T2>&& rhs) noexcept {
    if (this != &rhs) {
        assignFrom(std::move(rhs));
    }
    printLocation();
    std::cout << "Move Assignment Operator Complex : " << *this;
    return *this;
}

template<typename T1, typename T2>
Complex<T1, T2>::~Complex() noexcept {
    printLocation();
    if (m_pData != nullptr) {
        std::cout << "Destructor Complex : " << *this;
    }
    destroyData(m_pData);
}

template<typename T1, typename T2>
T1 Complex<T1, T2>::real() const noexcept {
    return (m_pData != nullptr) ? m_pData->m_Real : T1{};
}

template<typename T1, typename T2>
T2 Complex<T1, T2>::imaginary() const noexcept {
    return (m_pData != nullptr) ? m_pData->m_Imaginary : T2{};
}

template<typename T1, typename T2>
void Complex<T1, T2>::real(const T1& real) {
    printLocation();
    if (!m_pData) {
        m_pData = createData(T1(real), T2{});
    } else {
        m_pData->m_Real = real;
    }
}

template<typename T1, typename T2>
void Complex<T1, T2>::real(T1&& real) {
    printLocation();
    if (!m_pData) {
        m_pData = createData(std::move(real), T2{});
    } else {
        m_pData->m_Real = std::move(real);
    }
}

template<typename T1, typename T2>
void Complex<T1, T2>::imaginary(const T2& imaginary) {
    printLocation();
    if (!m_pData) {
        m_pData = createData(T1{}, T2(imaginary));
    } else {
        m_pData->m_Imaginary = imaginary;
    }
}

template<typename T1, typename T2>
void Complex<T1, T2>::imaginary(T2&& imaginary) {
    printLocation();
    if (!m_pData) {
        m_pData = createData(T1{}, std::move(imaginary));
    } else {
        m_pData->m_Imaginary = std::move(imaginary);
    }
}

template<typename T1, typename T2>
std::ostream& Complex<T1, T2>::print(std::ostream& os, const std::string& prefix) const noexcept {
    using std::abs;
    char plus = (imaginary() < 0) ? '-' : '+';
    return os << prefix << std::string("Complex Number is : ") << real() << plus << abs(imaginary()) << std::string("i\n");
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
void Complex<T1, T2>::assignFrom(const Complex<T1, T2>& rhs) {
    typename Complex<T1, T2>::Data* pData =
        (rhs.m_pData != nullptr) ? createData(T1(rhs.m_pData->m_Real), T2(rhs.m_pData->m_Imaginary)) : nullptr;
    typename Complex<T1, T2>::Data* oldData = m_pData;
    m_pData = pData;
    destroyData(oldData);
}

template<typename T1, typename T2>
void Complex<T1, T2>::assignFrom(Complex<T1, T2>&& rhs) noexcept {
    typename Complex<T1, T2>::Data* oldData = m_pData;
    m_pData = rhs.m_pData;
    destroyData(oldData);
    rhs.m_pData = nullptr;
}

template<typename T1, typename T2>
template<typename... Args>
typename Complex<T1, T2>::Data* Complex<T1, T2>::createData(Args&&... args) {
    printLocation();
    static_assert(sizeof...(Args) == 2, "Complex requires exactly 2 arguments");
    return createDataImpl(std::forward<Args>(args)...);
}

template<typename T1, typename T2>
typename Complex<T1, T2>::Data* Complex<T1, T2>::createDataImpl(T1&& real, T2&& imaginary) {
    typename Complex<T1, T2>::Data* pData = nullptr;
    bool bRealConstructed = false;
    bool bImgConstructed = false;

    try {
        pData = static_cast<Complex<T1, T2>::Data*>(::operator new(sizeof(Data)));
        if (pData) {
            new (&pData->m_Real) T1(std::move(real));
            bRealConstructed = true;
            new (&pData->m_Imaginary) T2(std::move(imaginary));
            bImgConstructed = true;
        }
    } catch (...) {
        if (pData) {
            if (bImgConstructed) {
                pData->m_Imaginary.~T2();
            }
            if (bRealConstructed) {
                pData->m_Real.~T1();
            }
            ::operator delete(pData);
            pData = nullptr;
        }
        throw;
    }
    return pData;
}

template<typename T1, typename T2>
void Complex<T1, T2>::destroyData(typename Complex<T1, T2>::Data*& pData) noexcept {
    if (pData != nullptr) {
        pData->m_Imaginary.~T2();
        pData->m_Real.~T1();
        ::operator delete(pData);
        pData = nullptr;
    }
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
    NewHandlerGuard gaurd(myHandler);
    return ::operator new(size);
}

template<typename T1, typename T2>
void Complex<T1, T2>::operator delete(void* pMem) noexcept(false) {
    std::cout << "Overloaded Operator Delete Called To Delete Instance of Class Complex<T1, T2>\n";
    if (pMem != nullptr) {
        ::operator delete(pMem);
        pMem = nullptr;
    }
}

template class Complex<int, int>;
template class Complex<int, double>;
template class Complex<double, double>;
template class Complex<double, int>;
