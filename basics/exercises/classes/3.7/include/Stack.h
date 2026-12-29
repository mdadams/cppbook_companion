#include <cstddef>
#include <iostream>

template<typename C>
class Stack
{
public:
    typedef typename C::value_type T;
    
    friend class Iterator;
    class Iterator;

    void push(T val)
    {
        m_container.push_back(val);
    }
    void pop()
    {
        m_container.pop_back();
    }
    T& top()
    {
        return m_container.back();
    }
    size_t size()
    {
        return m_container.size();
    }
    Iterator begin()
    {
        return Iterator(*this);
    }
    Iterator end()
    {
        Iterator it(*this);
        it.m_p = &m_container[m_container.size()];
        return it;
    }

    class Iterator
    {
        friend class Stack<C>;
    public:
        Iterator(Stack<C> & stack) : m_stack(stack)
        {
            m_p = &m_stack.m_container[0];
        };
        Iterator(const Iterator& other) = default;

        Iterator operator++(int) // postfix increment
        {
            Iterator it(*this);
            ++m_p;
            return it;
        }
        Iterator& operator++() // prefix increment
        {
            ++m_p;
            return *this;
        }
        T& operator*()
        {
            return *m_p;
        }
        T* operator->()
        {
            return m_p;
        }
        bool operator == (const Iterator & other)
        {
            return m_p == other.m_p;
        }
        bool operator != (const Iterator & other)
        {
            return m_p != other.m_p;
        }
        friend std::ostream& operator << (std::ostream& os, Iterator& it)
        {
            os << *it;
            return os;
        }


    private:
        T* m_p;
        Stack<C> & m_stack;
    };
private:
    C m_container;
};