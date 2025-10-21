import numpy as np

mat1 = np.array([[1 , 2] ,[3 ,4]])
mat2 = np.array([[5 ,6 ] , [7 ,8]])
mat3 = np.dot(mat1 , mat2)
print(mat3)
mat4 = mat1 @ mat2
print(mat4)
mat5 = mat4.T
print(mat5)
identity_matr = np.eye(4)
print(identity_matr)
mat4_inv = np.linalg.inv(mat4)
print(f"mat4 is\n{mat4}")
print(f"mat4 inverse is\n {mat4_inv}")
mat4_mult_inv = np.dot(mat4 , mat4_inv)
print(mat4_mult_inv)
det_mat = np.linalg.det(mat4)
print(f"the determinant\n{det_mat}")
