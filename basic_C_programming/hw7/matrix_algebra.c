#include "matrix_algebra.h"
#include <stdio.h>
#include <stdlib.h>

//define a struct to represent an n by m matrix. 
// the entries of this matrix should be doubles.
struct matrix 
{
	int n;
	int m;
	double * ent;
};


mat* create_matrix(int n, int m)
{
	//Fill this function to return an n x m matrix of zeros.
	//The matrix should be allocated on the heap (that is, you return a mat* pointer)
	if (n == 0 || m == 0) {
		return NULL;
	}
	mat * matrix = malloc(sizeof(mat));
	if (matrix == NULL) {
		return NULL;
	}
	matrix -> ent = malloc(sizeof(double) * n * m);
	matrix -> n = n;
	matrix -> m = m;

	for (int i = 0; i < (n * m); i++) {
		matrix -> ent[i] = 0;
	}
	return matrix; 
}

mat* matrix_read(char* filename)
{
	//given a filename, read the next matrix stored in that file.
	// remember, matrices are stored in binary files in the following format:
	// int n, int m, nxm doubles, where n is the num of rows, m the num of columns and the following doubles are the n rows of m elements in the matrix.
	// if reading the matrix fails for whatever reason, you should return NULL.
	FILE *fp = fopen(filename, "rb");
	if (fp == NULL) {
		return NULL;
	}

	int nmbuf[2]; // first n then m
	if (fread(nmbuf, sizeof(int), 2, fp) != 2) {
		fclose(fp);
		return NULL;
	};

	mat * matrix = create_matrix(nmbuf[0], nmbuf[1]);
	if (matrix == NULL) {
		fclose(fp);
		return NULL;
	}
	
	fread(matrix -> ent, sizeof(double), nmbuf[0] * nmbuf[1], fp);

	fclose(fp);
	return matrix;
}

mat* matrix_multiply(mat* A, mat*B)
{
	//fill this function to return a new matrix AB, the product of A and B. Return NULL if the product does not exist.
	if (A -> m != B -> n) {
		return NULL;
	}

	mat * AB = create_matrix(A -> n, B -> m);
	if (AB == NULL) {
		return NULL;
	}

	double * tempA = A -> ent;
	double * tempB = B -> ent;
	int idx = 0;

	for (int i = 0; i < A -> n; i ++) { //track row of A
		for (int j = 0; j < B -> m; j++) {
			tempB = B -> ent + j;
			tempA = A -> ent + i * A -> m;
			for (int k = 0; k < B -> n; k++) {
				AB -> ent[idx] += *tempA * *tempB;
				tempA++;
				tempB += B -> m;
			}
			idx++;
		}

	}
	return AB;
}

mat* matrix_add(mat* A, mat* B)
{
	//fill this function to return the matrix A+B, the addition of A and B. Return NULL if the addition does not exist.
	if (A -> n != B -> n || A -> m != B -> m) {
		return NULL;
	}

	mat * AB = create_matrix(A -> n, A -> m);
	if (AB == NULL) {
		return NULL;
	}

	int ct = A -> n * A -> m;

	for (int i = 0; i < ct; i++) {
		AB -> ent[i] = A -> ent[i] + B -> ent[i];
	}

	return AB;
}

void matrix_free(mat* A)
{
	//fill in this funciton to free the matrix A.
	if (A != NULL) {
		free(A -> ent);	
		free(A);
	}
}

int matrix_write(char* filename, mat* A)
{
	// write A to the binary file filename. If this fails for whatever reason, return 0.
	if (A == NULL || A -> ent == NULL) {
		return 0;
	}
	FILE * fp = fopen(filename, "wb");
	if (fp == NULL) {
		return 0;
	}
	fwrite(&A -> n, sizeof(int), 1, fp);
	fwrite(&A -> m, sizeof(int), 1, fp);
	fwrite(A -> ent, sizeof(double), A -> n * A -> m, fp);
	fclose(fp);
	return 1;
}

// fill this function to return a new matrix cA, that is, A with each entry multiplied by c.
mat* matrix_scale(double c, mat* A)
{
	mat * cA = create_matrix(A -> n, A -> m);
	if (cA == NULL) {
		return NULL;
	}

	int ct = A -> n * A -> m;

	for (int i = 0; i < ct; i++){
		cA -> ent[i] = A -> ent[i] * c;
	}
	return cA;
}





