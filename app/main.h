 #pragma once
 #include <memory>
 
 template <typename T>
 class MathsOperation
 {
 public:
    MathsOperation(T x, T y):m_x(std::make_unique<T>(x)), m_y(std::make_unique(y)) {}
    ~MathsOperation() = default;
        
    T sum(void) const
    {
        return (*m_x + *m_y);
    }

private:
    std::unique_ptr<T> m_x;
    std::unique_ptr<T> m_y;
};