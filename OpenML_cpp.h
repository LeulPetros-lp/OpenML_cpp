#ifndef OpenML_cpp
#define OpenML_cpp

#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <utility>

typedef std::vector<double> Vector;

// Matrix Definition: (row, columns)
typedef std::vector<Vector> Matrix;


// DESCR: Transpose Function
// DESCR: input - the target matrix  return - transposed matrix
Matrix transpose(const Matrix& original_matrix) {
    int rows = original_matrix.size();
    int columns = original_matrix[0].size();
    
    Matrix new_matrix(columns, Vector(rows)); // NB: Vector(rows) -> rows is the size of the   {{}, {}}
    
    // NB: Transpose Logic
    for(int i = 0; i < rows; ++i) {
        for(int j = 0; j < columns; ++j) {
            // original_matrix[row_index][column_index] -> new_matrix[column_index][row_index]
            new_matrix[j][i] = original_matrix[i][j];
        }
    }

    return new_matrix;
}

 
// DESCR: Preview Function
// DESCR: input - matrix, preview_shape:boolean return - structured matrix preview and dimension preview given the argument
void preview(const Matrix& matrix, bool preview_shape=true){
    int rows = matrix.size(); int columns = matrix[0].size(); // NB: Assuming all rows store vectors with the same size
    for(int i = 0; i < rows; ++i) {
        for(int j = 0; j < columns; ++j) {
            std::cout << matrix[i][j] << "\t";
        }
        std::cout << std::endl;
    }

    // NB: Preview shape based argument
    (preview_shape && printf("\nshape: (%s,%s)\n\n", std::to_string(rows).c_str(), std::to_string(columns).c_str()));

}

// DESCR: Matrix Multiplication 
// DESCR: input - matrix_1, matrix_2  return - output matrix (matrix_1.rows, matrix_2.columns)
// TODO: Debug Logical Error
Matrix matmul(Matrix& matrix_1, Matrix& matrix_2) {
    // NB: Get and store the dimensions
    int r1 = matrix_1.size(), c1 = matrix_1[0].size();
    int r2 = matrix_2.size(), c2 = matrix_2[0].size();

    // if(r1 != c2) throw std::invalid_argument<< "Invalid Shape" << std::endl; return Matrix(-1);
    Matrix results(r1, Vector(c2));

    for(int i = 0; i < r1; ++i) {
        for(int j = 0; j < c2; ++j) {
            for(int k = 0; k < r2; ++k) {
                results[i][j]+=matrix_1[i][k]*matrix_2[k][j];
            }
        }
    }

    return results;
}








#endif