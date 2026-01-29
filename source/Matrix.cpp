#include <cstddef>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include "Matrix.h"


namespace linalg{

Matrix::Matrix(size_t rows)
{
    if (rows == 0)
    {
        m_rows = 0; 
        m_columns = 0;
        m_capacity = 0;
        m_ptr = nullptr;
    }
    else 
    {
        m_rows = rows;
        m_columns = 1;
        m_capacity = rows;
        m_ptr = new double[m_capacity] ();
    }
}


Matrix::Matrix(size_t rows, size_t columns)
{
    if ((rows == 0  && columns != 0) || (columns == 0 && rows != 0))
    {
        throw std::invalid_argument("Cannot reshape matrix to 0 cols or rows\n");
    }
	m_rows = rows;
	m_columns = columns;
	m_capacity = rows * columns;
	m_ptr = new double[m_capacity] ();
}

Matrix::Matrix (const Matrix & obj) : m_rows(obj.m_rows), m_columns(obj.m_columns), 
    m_capacity(obj.size()), m_ptr(obj.m_capacity == 0 ? nullptr : new double[obj.m_capacity]) 
    {
        if (obj.m_ptr != nullptr)
            for (size_t i = 0; i != obj.m_rows * obj.m_columns; ++i)
                m_ptr[i] = obj.m_ptr[i];
    }



Matrix::Matrix(Matrix&& obj) noexcept: m_ptr(obj.m_ptr), m_rows(obj.m_rows), m_columns(obj.m_columns), m_capacity(obj.m_capacity)
{
    obj.m_ptr = nullptr;
    obj.m_rows = 0;
    obj.m_columns = 0;
    obj.m_capacity = 0;    
}

Matrix::Matrix(std::initializer_list<double> list)
{
    m_rows = list.size();
    m_capacity = list.size();
    if (list.size() == 0)
    {
        m_columns = 0;
    }
    else
    {
        m_columns = 1;
    }

    m_ptr = new double[m_capacity];
    double* ptr = m_ptr;
    for (double val: list)
    {
        *ptr = val;
        ++ptr;
    }
}

Matrix::Matrix (std::initializer_list<std::initializer_list<double>> list)
    {
        m_rows = list.size();
        if (m_rows > 0)
            m_columns = list.begin() -> size();
        else
            m_columns = 0;  
        m_capacity = m_rows * m_columns;
        m_ptr = new double[m_capacity];
        size_t i = 0;
        for (const std::initializer_list<double> & row: list)
        {
            if (row.size() != m_columns)
            {
                delete[] m_ptr;
                throw std::invalid_argument("Different rows have different sizes\n");
            }
            for (double element : row)
            {
                m_ptr[i] = element;
                ++i;
            }
        }
    }


Matrix CreatIdentityMatrix(size_t size)
{   
    Matrix result(size, size);
    for (size_t i = 0; i != size; ++i)
    {
        for (size_t j = 0; j != size; ++j)
        {
            if (i != j)
            {
                result(i, j) = 0.0;
            }
            else
            {
                result(i, j) = 1.0;
            }
            
        }
    }
        
    return result;
}



// assignment operators
    Matrix & Matrix::operator= (const Matrix & obj)
    {   
        if (this == &obj)
        {
            return *this;
        }
        if (m_capacity < obj.size())
        {   
            m_capacity = obj.size();
            delete[] m_ptr;                
            m_ptr = new double[obj.m_capacity];
        }
        m_rows = obj.m_rows;
        m_columns = obj.m_columns;  
        for (size_t i = 0; i != obj.size(); ++i)
        {
            m_ptr[i] = obj.m_ptr[i];
        }
        return *this;
    }


void Matrix::swap(Matrix& obj) noexcept
{
    std::swap(m_ptr, obj.m_ptr);
    std::swap(m_rows, obj.m_rows);
    std::swap(m_columns, obj.m_columns);
    std::swap(m_capacity, obj.m_capacity);
}

void swap(Matrix & matrix1, Matrix & matrix2) noexcept
{
    matrix1.swap(matrix2);
}


Matrix& Matrix::operator=(Matrix&& obj) noexcept
{
    swap(obj);
    return *this;
}

void Matrix::reserve(size_t sizee)
{
    if (m_capacity > sizee)
    {
        return;
    }

    double* ptr = new double[sizee];
    for (size_t i = 0; i < size(); ++i)
    {
        ptr[i] = m_ptr[i];
    }

    delete [] m_ptr;
    m_ptr = ptr;
    m_capacity = sizee;
}




void Matrix::reshape(size_t rows, size_t columns)
{
    if ((rows == 0  && columns != 0) || (columns == 0 && rows != 0))
    {
        throw std::invalid_argument("Cannot reshape matrix to 0 cols or rows\n");
    }
    if (rows * columns > m_capacity)
    {
        reserve(rows * columns);
    }

    for (size_t i = rows * columns; i < size(); ++i)
    {
        m_ptr[i] = 0;
    }

    m_columns = columns;
    m_rows = rows;
}

void Matrix::clear() noexcept
{
    m_columns = 0;
    m_rows = 0;
}

void Matrix::shrink_to_fit()
{
    if (m_capacity == size())
    {
        return;
    }
    if (size() == 0)
    {
        delete[] m_ptr;
        m_ptr = nullptr;
        m_capacity = 0;
        return;
    }

    double* ptr = new double[size()];
    for (size_t i = 0; i != size(); ++i)
    {
        ptr[i] = m_ptr[i];
    }

    delete [] m_ptr;
    m_ptr = ptr;
    m_capacity = size();
}

Matrix Matrix::operator-() const
{
    Matrix result(*this);
    for (size_t i = 0; i < result.size(); ++i) {
        result.m_ptr[i] = -result.m_ptr[i];
    }
    return result;
}

Matrix& Matrix::operator-=(const Matrix& obj)
{
    if (m_rows != obj.rows() || m_columns != obj.columns())
    {
        throw std::invalid_argument("Different shapes of args\n");
    }
    double* ptr = m_ptr;
    for (double value: obj)
    {
        *ptr -= value;
        ++ptr;
    }

    return *this;
}

Matrix& Matrix::operator+=(const Matrix& obj)
{
    if (m_rows != obj.rows() || m_columns != obj.columns())
    {
        throw std::invalid_argument("Different shapes of args\n");
    }
    double* ptr = m_ptr;
    for (double value: obj)
    {
        *ptr += value;
        ++ptr;
    }

    return *this;
}

Matrix operator-(const Matrix& obj1, const Matrix& obj2) 
{
    Matrix obj = obj1;
    obj -= obj2;
    return obj;
}

Matrix operator+(const Matrix& obj1, const Matrix& obj2) 
{
    Matrix obj = obj1;
    obj += obj2;
    return obj;
}


Matrix& Matrix::operator*=(double val)
{
    double* ptr = m_ptr;
    for (double& element: *this)
    {
        element *= val;
    }

    return *this;
}

Matrix& Matrix::operator*=(const Matrix& obj)
{
    if (m_columns != obj.m_rows)
    {
        throw std::invalid_argument("operator*=: cannot multiply matrixes with this shapes\n");
    }
    
    Matrix obj1(m_rows, obj.m_columns);
    for (size_t i = 0; i < m_rows; ++i)
    {
        for (size_t j = 0; j < obj.m_columns; ++j)
        {
            double sum = 0.0;
            for (size_t k = 0; k < m_columns; ++k)
            {
                sum += m_ptr[i * m_columns + k] * obj.m_ptr[k * obj.m_columns + j];
            }
            obj1.m_ptr[i * obj.m_columns + j] = sum;
        }
    }

    *this = std::move(obj1);
    return *this;
}



Matrix operator*(const Matrix& obj1, const Matrix& obj2)
{
    Matrix obj = obj1;
    obj *= obj2;
    return  obj;
}

Matrix operator*(const Matrix& obj, double koef)
{
    Matrix obj1 = obj;
    obj1 *= koef;
    return obj1; 
}

Matrix operator*(double koef, const Matrix& obj)
{
    Matrix obj1 = obj;
    obj1 *= koef;
    return obj1; 
}

bool is_equal(double val1, double val2)
{
    if (val1 >= val2)
    {
        return val1 - val2 <= ACCURACY;
    }

    return val2 - val1 <= ACCURACY;
}

bool operator==(const Matrix& obj1, const Matrix& obj2) {
    if (obj1.rows() != obj1.rows() || obj1.columns() != obj2.columns()) 
    {
        return false;
    }
    for (size_t i = 0; i < obj1.size(); i++) {
        if (!is_equal(obj1.begin()[i], obj2.begin()[i])) 
        {
            return false;
        }
    }
    return true;
}




bool operator!=(const Matrix& A, const Matrix& B) {
    return !(A == B);
}

// element access
double& Matrix::operator()(size_t i, size_t j)
{
    if (i >= m_rows || j >= m_columns) {
        throw std::out_of_range("Matrix index out of range");
    }
    return m_ptr[i * m_columns + j];
}

const double& Matrix::operator()(size_t i, size_t j) const
{
    if (i >= m_rows || j >= m_columns) {
        throw std::out_of_range("Matrix index out of range");
    }
    return m_ptr[i * m_columns + j];
}

double Abs(double number)
{
    if (number < 0)
    {
        return -number;
    }
    return number;
}



double Matrix::norm () const
    {   
        if (empty())
        {
            throw std::invalid_argument("Matrix is empty\n");
        }
        if (size() == 1)
        {
            return Abs((*this)(0,0));
        }
        double result = 0;
        for (size_t i = 0; i != m_rows; ++i)
        {
            for (size_t j = 0; j != m_columns; ++j)
            {
                result += (*this)(i,j) * (*this)(i,j);
            }
        }

        return std::sqrt(result);
    }


double Matrix::trace() const
{
    if (rows() == 0 && columns() == 0)
    {
        throw std::runtime_error("Matrix is empty\n");
    }
    if (m_rows != m_columns)
    {
        throw std::invalid_argument("Matrix is not squared\n");
    }
    if (size() == 1)
    {
        return (*this)(0,0);
    }
    double result = 0;
    for (size_t i = 0; i != m_rows; i++)
    {
        result += (*this)(i,i);
    }
    return result;
    }




Matrix& Matrix::gauss_forward_help()
{
    m_minus_power = 0;
    size_t n_rows = rows();
    size_t n_cols = columns();

    for (size_t i = 0; i < n_rows; ++i)
    {
        double element = (*this)(i, i);

        if (Abs(element) < ACCURACY)
        {
            size_t n_swap = n_rows;
            for (size_t k = i + 1; k < n_rows; ++k)
            {
                if (Abs((*this)(k, i)) > ACCURACY)
                {
                    n_swap = k;
                    break;
                }
            }

            if (n_swap != n_rows)
            {
                for (size_t j = 0; j < n_cols; ++j)
                {
                    std::swap((*this)(i, j), (*this)(n_swap, j));
                }

                m_minus_power += 1;
                element = (*this)(i, i);
            }
            else {
                continue;
            }
        }

        for (size_t k = i + 1; k < n_rows; ++k)
        {
            if (Abs((*this)(k, i)) < ACCURACY)
                continue;

            double koef = (*this)(k, i) / element;
            for (size_t j = 0; j < n_cols; ++j)
            {
                (*this)(k, j) -= koef * (*this)(i, j);

                if (Abs((*this)(k, j)) < ACCURACY)
                    (*this)(k, j) = 0.0;
            }
        }

        if (Abs((*this)(i, i)) < ACCURACY)
            (*this)(i, i) = 0.0;
    }

    return *this;
}

Matrix& Matrix::gauss_forward()
{
    Matrix A(*this);
    A.gauss_forward_help();
    for (size_t n = 0; n < A.rows(); n++)
    {
        double koef = A(n, n);
        if (Abs(koef) < ACCURACY)
        {
            continue;
        }
        for (size_t j = 0; j < A.columns(); j++)
        {
            A(n, j) = A(n, j) / koef;
            if (Abs(A(n , j)) < ACCURACY)
            {
                A(n, j) = 0.0;
            }
        }
    }

    (*this) = A;
    return (*this);
}

Matrix& Matrix::gauss_backward_help() 
{
    size_t n_rows = rows();
    size_t n_cols = columns();

    Matrix A(*this);

    

    (*this).gauss_forward_help();


    for (size_t i = 0; i < n_rows; ++i)
    {
        const size_t k = n_rows - 1 - i;   
        double element = (*this)(k, k);

        if (Abs(element) < ACCURACY) 
        {
            continue;
        }

        for (size_t j = 0; j < n_cols; ++j) 
        {
            (*this)(k, j) /= element;
            if (Abs((*this)(k, j)) < ACCURACY)
            {
                (*this)(k, j) = 0.0;
            } 
        }
        (*this)(k, k) = 1.0;

        
        for (size_t m = 0; m < k; ++m)
        {
            const double val = (*this)(m, k);
            if (Abs(val) < ACCURACY) 
            {
                continue;
            }

            for (size_t j = 0; j < n_cols; ++j) 
            {
                (*this)(m, j) -= val * (*this)(k, j);
                if (Abs((*this)(m, j)) < ACCURACY) 
                {
                    (*this)(m, j) = 0.0;
                }
            }
            (*this)(m, k) = 0.0; 
        }
    }
    return *this;
}

Matrix& Matrix::gauss_backward() 
{
    size_t n_rows = rows();
    size_t n_cols = columns();

    Matrix A(*this);

    if (*this != A.gauss_forward_help())
    {
        throw std::invalid_argument("Matrix is not upper triang\n");
    }

    // (*this).gauss_forward();


    for (size_t i = 0; i < n_rows; ++i)
    {
        const size_t k = n_rows - 1 - i;   
        double element = (*this)(k, k);

        if (Abs(element) < ACCURACY) 
        {
            continue;
        }

        for (size_t j = 0; j < n_cols; ++j) 
        {
            (*this)(k, j) /= element;
            if (Abs((*this)(k, j)) < ACCURACY)
            {
                (*this)(k, j) = 0.0;
            } 
        }
        (*this)(k, k) = 1.0;

        
        for (size_t m = 0; m < k; ++m)
        {
            const double val = (*this)(m, k);
            if (Abs(val) < ACCURACY) 
            {
                continue;
            }

            for (size_t j = 0; j < n_cols; ++j) 
            {
                (*this)(m, j) -= val * (*this)(k, j);
                if (Abs((*this)(m, j)) < ACCURACY) 
                {
                    (*this)(m, j) = 0.0;
                }
            }
            (*this)(m, k) = 0.0; 
        }
    }
    return *this;
}



size_t Matrix::rank() const
{
    if (rows() == 0 || columns() == 0)
    {
        return 0;
    } 


    Matrix copy(*this);

    
    copy.gauss_forward_help();



    const size_t n_rows = copy.rows();
    const size_t n_cols = copy.columns();

    size_t rank = 0;
    for (size_t n = 0; n < n_cols && n < n_rows; ++n)
    {
        if (Abs(copy(n, n)) > ACCURACY)
        {
            rank++;
        }
    }

    return rank;


}

double Matrix::det() const
{
    if (rows() == 0 && columns() == 0)
    {
        throw std::runtime_error("Matrix is empty\n");
    } 
    if (rows() != columns())
    {
        throw std::runtime_error("Matrix must be squared\n");
    }

    Matrix A(*this);
    A.gauss_forward_help();

    const size_t n = A.rows();

    for (size_t i = 0; i < n; ++i)
    {
        if (Abs(A(i, i)) < ACCURACY)
        {
            return 0.0;
        }
    }

    double det = 1.0;
    for (size_t i = 0; i < n; ++i)
    {
        det *= (A(i, i));
    }

    double sign = (A.m_minus_power & 1) ? -1.0 : 1.0;
    det = sign * (det);

    if (Abs(det) < ACCURACY) det = 0.0;
    return det;
}

std::ostream& operator << (std::ostream& stream, const Matrix& matrix)
{
    if (matrix.empty())
    {
        return stream << "||";
    }

    const size_t n_rows = matrix.rows();
    const size_t n_cols = matrix.columns();

    size_t* width = new size_t[n_cols] ();

    std::ostringstream out;
    out.copyfmt(stream);

    for (size_t i = 0; i < n_rows; ++i)
    {
        for (size_t j = 0; j < n_cols; ++j)
        {
            out.str("");
            out.clear();
            out << matrix(i, j);
            std::string str = out.str();
            if (str.length() > width[j])
            {
                width[j] = str.length();
            }
        }
    }

    for (size_t i = 0; i < n_rows; ++i)
    {
        stream << "|";
        for (size_t j = 0; j < n_cols; ++j)
        {
            out.str("");
            out.clear();
            out << matrix(i, j);
            std::string str = out.str();
            if (width[j] > str.length())
            {
                stream << std::string(width[j] - str.length(), ' ');
            }
            stream << str;

            if (j + 1 < n_cols)
            {
                stream << ' ';
            }
        }
        
        stream << "|\n";
    }

    delete [] width;
    
    return stream;
}

std::istream& operator>>(std::istream& is, Matrix& mat) 
{
    Matrix tmp;

    std::size_t row_count = 0;
    std::size_t col_count = 0;
    bool first_row_parsed = false;
    std::size_t input_row = 0;

    auto make_error = [](std::size_t row, const std::string& msg) {
        return std::runtime_error(
            "Matrix::operator>> input error at row " + std::to_string(row) + ": " + msg
        );
    };

    while (true) 
    {
        is >> std::ws;
        int peeked = is.peek();
        if (peeked == EOF) break;

        char left_bar{};
        if (!(is >> left_bar)) break;

        ++input_row;

        if (left_bar != '|') throw make_error(input_row, "expected '|' at row start");

        if (!first_row_parsed) {
            std::size_t elems_in_row = 0;

            while (true) 
            {
                is >> std::ws;
                int ch_i = is.peek();
                if (ch_i == EOF) throw make_error(input_row, "unexpected EOF before closing '|'");

                char ch = static_cast<char>(ch_i);
                if (ch == '|') 
                {
                    is.get();
                    break;
                }

                double value{};
                if (!(is >> value)) throw make_error(input_row, "failed to read matrix element");

                tmp.reshape(1, elems_in_row + 1);
                tmp(0, elems_in_row) = value;
                ++elems_in_row;
            }

            col_count = elems_in_row;
            first_row_parsed = true;
            row_count = 1;
        } else 
        {
            if (col_count == 0) throw make_error(input_row, "empty matrix with multiple rows");

            const std::size_t new_row_idx = row_count;
            tmp.reshape(row_count + 1, col_count);

            std::size_t col_idx = 0;

            while (true) 
            {
                is >> std::ws;
                int ch_i = is.peek();
                if (ch_i == EOF) throw make_error(input_row, "unexpected EOF before closing '|'");

                char ch = static_cast<char>(ch_i);
                if (ch == '|') 
                {
                    is.get();
                    break;
                }

                double value{};
                if (!(is >> value)) throw make_error(input_row, "failed to read matrix element");
                if (col_idx >= col_count) throw make_error(input_row, "inconsistent number of elements in row");

                tmp(new_row_idx, col_idx) = value;
                ++col_idx;
            }

            if (col_idx != col_count) throw make_error(input_row, "inconsistent number of elements in row");

            ++row_count;
        }
    }

    if (!first_row_parsed) 
    {
        mat = Matrix{};
        return is;
    }

    if (col_count == 0 && row_count > 1) throw std::runtime_error("Matrix::operator>> input error: empty matrix with multiple rows");

    mat = std::move(tmp);
    return is;
}





Matrix concatenate(const Matrix& matrix1, const Matrix& matrix2)
{
    if (matrix1.rows() != matrix2.rows())
    {
        throw std::runtime_error("Invalid sizes of matrixes to concatenate\n");
    }

    Matrix result(matrix1.rows(), matrix1.columns() + matrix2.columns());

    for (size_t i = 0; i < matrix1.rows(); ++i)
    {
        for (size_t j = 0; j < matrix1.columns(); ++j)
        {
            result(i, j) = matrix1(i, j);
        }
            
        for (size_t j = 0; j < matrix2.columns(); ++j)
        {
            result(i, matrix1.columns() + j) = matrix2(i, j);  
        }
    }
    return result;
}

Matrix transpose(const Matrix &matrix) noexcept
{
    Matrix temp(matrix.columns(), matrix.rows());
    for (size_t i = 0; i < matrix.rows(); ++i)
    {
        for (size_t j = 0; j < matrix.columns(); ++j)
        {
            temp(j , i) = matrix(i, j);
        }
    }

    return temp;
}

Matrix invert(const Matrix& matrix)
{
    if (matrix.empty())
    {
        throw std::invalid_argument("Empty matrix can't have invert matrix\n");
    }
    if (matrix.columns() != matrix.rows())
    {
        throw std::invalid_argument("Matrix is not squared\n");
    }

    if (matrix.columns() != matrix.rank())
    {
        throw std::invalid_argument("Matrix is degenerate\n");
    }


    const size_t n = matrix.rows();

    Matrix ident = CreatIdentityMatrix(n);
    Matrix res   = concatenate(matrix, ident);

    res.gauss_backward_help();  

    for (size_t i = 0; i < n; ++i)
        for (size_t j = 0; j < n; ++j)
            ident(i, j) = res(i, n + j);

    return ident;
}

linalg::Matrix power(const linalg::Matrix& matrix, int n)
{
    if (matrix.rows() != matrix.columns())
        throw std::invalid_argument("Matrix is not squared\n");

    if (n == 0)
        return CreatIdentityMatrix(matrix.rows());

    bool is_negative = false;
    Matrix base = matrix;
    if (n < 0)
    {
        base = invert(matrix);
        n = -n;
    }

    Matrix result = CreatIdentityMatrix(matrix.rows());

    for (size_t i = 0; i < n; ++i)
    {
        result = result * base;
    }

    return result;
}


Matrix solve(const Matrix& matrix, const Matrix& vector)
{
    if (vector.rows() != matrix.rows())
    {
        throw std::invalid_argument("Different sizes of matrix and vector\n");
    }

    if (vector.columns() != 1)
    {
        throw std::invalid_argument("Vectror isn't vectror\n");
    }

    Matrix system = concatenate(matrix, vector);

    if (matrix.rank() == 0)
    {
        throw std::invalid_argument("No solution\n");
    }

    if (matrix.rank() < system.rank())
    {
        throw std::invalid_argument("No solution\n");
    }

    if ((matrix.rank() < matrix.columns()) && (matrix.rank() == system.rank()))
    {
        throw std::invalid_argument("System has inf solutions\n");
    }

    system.gauss_forward_help().gauss_backward_help();

    Matrix answer(system.rows(), 1);

    for (size_t i = 0; i != system.rows(); ++i)
    {
        answer(i, 0) = system(i, system.columns() - 1);
    }

    return answer;
}

}