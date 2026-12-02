#include "SR_functions.hpp"

dense::matrix<dataType> opD(const dense::matrix<dataType>& x)
{
    size_t rows = x.get_dim_size(0);
    size_t cols = x.get_dim_size(1);

    dense::matrix<dataType> grad_field = {rows, cols, 2};

    if (rows == 0 || cols == 0) return grad_field;

    // Horizontal forward difference - Channel 1 
    for (size_t i = 0; i < rows; ++i)
    {
        for (size_t j = 0; j < (cols - 1); ++j)
        {
            grad_field(i, j, size_t{0}) = x(i, j + 1) - x(i, j);
        }
    }

    // Vertical forward difference - Channel 2
    for (size_t i = 0; i < (rows - 1); ++i)
    {
        for (size_t j = 0; j < cols; ++j)
        {
            grad_field(i, j, size_t{1}) = x(i + 1, j) - x(i, j);
        }
    }

    return grad_field;
}