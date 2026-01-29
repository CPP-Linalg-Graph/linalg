#pragma once
#include <cstddef>
#include <cstdio>
#include <ostream>
#include <initializer_list>
#define ACCURACY 1e-10

namespace linalg
{
    class Matrix {
        public:
            // methods
            size_t rows() const noexcept {return m_rows; };
            size_t columns() const noexcept {return m_columns; }
            bool empty() const noexcept {return m_rows == 0 || m_columns == 0; }
            size_t capacity() const noexcept {return m_capacity; };
            size_t size() const noexcept {return m_rows * m_columns; }
            //constructors
            Matrix() noexcept = default;
            explicit Matrix(size_t rows); //done //(0 можно) //done
            Matrix(size_t rows, size_t columns); //done //исключение (то же самое что в решейпе) //done
            Matrix(const Matrix& obj); //done //логика
            Matrix(Matrix&& obj) noexcept; //done
            Matrix(std::initializer_list<double> list); //done //пустая матрица //done
            Matrix(std::initializer_list<std::initializer_list<double>>); //done //исключение //done
            // iterators
            double* begin() noexcept {return m_ptr; }; //done
            const double* begin() const noexcept {return m_ptr; }; //done

            double* end() noexcept {return m_ptr ? m_ptr + size() : m_ptr; }; //done
            const double* end() const noexcept {return m_ptr ? m_ptr + size() : m_ptr; }; //done
            // operators
            Matrix& operator=(const Matrix& obj); //done //исправить условие //done
            Matrix& operator=(Matrix&& obj) noexcept; //done
            // methods
            void reserve(size_t sizee); //done //доделать (0 0 можно)
            void reshape(size_t rows, size_t columns); //done //исключение 
            void clear() noexcept; //done
            void shrink_to_fit(); //done
            void swap(Matrix& obj) noexcept; //done
            // operators
            Matrix operator+() const {return *this; }; //done // исключения ко всем операторам
            Matrix& operator+=(const Matrix& onj); //done
            Matrix operator-() const; //done
            Matrix& operator-=(const Matrix& onj); //done
            Matrix& operator*=(double val); //done
            Matrix& operator*=(const Matrix& obj); //done

            // element access
            double& operator()(size_t i, size_t j);
            const double& operator()(size_t i, size_t j) const;
            // math methods
            double norm() const; //done
            double trace() const; //done
            double det() const;  //done
            size_t rank() const; //done
            Matrix& gauss_forward_help(); //done
            Matrix& gauss_forward();
            Matrix& gauss_backward(); //done //исправить
            Matrix& gauss_backward_help();


        private:
            double *m_ptr = nullptr;
            size_t m_rows = 0;
            size_t m_columns = 0;
            size_t m_capacity = 0;
            size_t m_minus_power = 0;
    };
    

    Matrix operator+(const Matrix& obj1, const Matrix& obj2); //done
    Matrix operator-(const Matrix& obj1, const Matrix& obj2); //done
    Matrix operator*(const Matrix& obj1, const Matrix& obj2); //done
    Matrix operator*(const Matrix& obj, double koef); //done
    Matrix operator*(double koef, const Matrix& obj); //done


    bool operator==(const Matrix& obj1, const Matrix& obj2); //done
    bool operator!=(const Matrix& obj1, const Matrix& obj2); //done

    std::ostream& operator << (std::ostream& stream, const Matrix& matrix); //done
    std::istream& operator >> (std::istream& is, Matrix& mat); //done

    void swap (Matrix & matrix1, linalg::Matrix & matrix2) noexcept; //done

    Matrix CreatIdentityMatrix(size_t size); //done

    Matrix concatenate(const Matrix& matrix1, const Matrix& matrix2); //done
	Matrix transpose(const Matrix& matrix) noexcept; //done
	Matrix invert(const Matrix& matrix); //done //проверить
	Matrix power(const Matrix& matrix, int power); //done
	Matrix solve(const Matrix& matrix, const Matrix& vector); //done //добавить гаусс форвард

}










