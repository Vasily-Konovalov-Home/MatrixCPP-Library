#include "Matrix.h"

namespace OOP_Lab {
    /*======================   Конструктор   ======================*/

Matrix::Matrix(size_t row, size_t column)
	:row(row), column(column)
{
	if (!row || !column)
		throw std::invalid_argument("Matrix dimensions cannot be zero");

	Arr = new double* [row];

	for (size_t i = 0; i < row; i++)
		Arr[i] = new double[column];
}

/*======================   Копирование   ======================*/

Matrix::Matrix(const Matrix& base)
	:row(base.row), column(base.column), Arr(new double* [base.row]), swap_count(base.swap_count)
{
	for (size_t i = 0; i < row; i++)
		Arr[i] = new double[column];

	for (size_t i = 0; i < row; i++)
		for (size_t j = 0; j < column; j++)
			Arr[i][j] = base.Arr[i][j];
}

Matrix& Matrix::operator=(const Matrix& base)
{
	if (this != &base)
	{
		if (Arr)
			this->clearARR();

		row = base.row;
		column = base.column;
		swap_count = base.swap_count;
		this->Arr = new double* [row];

		for (size_t i = 0; i < row; i++)
			Arr[i] = new double[column];

		for (size_t i = 0; i < row; i++)
			for (size_t j = 0; j < column; j++)
				Arr[i][j] = base.Arr[i][j];
	}
	return *this;
}

/*======================   Перемещение   ======================*/

Matrix::Matrix(Matrix&& base) noexcept
	:row(base.row), column(base.column), Arr(base.Arr), swap_count(base.swap_count)
{
	base.row = 0;
	base.column = 0;
	base.swap_count = 0;
	base.Arr = nullptr;
}

Matrix& Matrix::operator=(Matrix&& base) noexcept
{
	if (this != &base)
	{
		this->clearARR();

		row = base.row;
		column = base.column;
		Arr = base.Arr;
		swap_count = base.swap_count;

		base.row = 0;
		base.column = 0;
		base.swap_count = 0;
		base.Arr = nullptr;
	}
	return *this;
}

/*======================   Очистка   ======================*/

Matrix::~Matrix()
{
	clearARR();
}

void Matrix::clearARR() noexcept
{
	if (Arr)
	{
		for (size_t i = 0; i < row; i++)
			delete[] Arr[i];
		delete[] Arr;
	}
	row = 0;
	column = 0;
}

/*======================   Оператор (row,column)   ======================*/

double& Matrix::operator()(size_t row, size_t column)
{
	if (row >= this->row || column >= this->column)
		throw std::out_of_range("Index out of range");

	return Arr[row][column];
}

const double& Matrix::operator()(size_t row, size_t column) const
{
	if (row >= this->row || column >= this->column)
		throw std::out_of_range("Index out of range");

	return Arr[row][column];
}

/*======================   АвтоЗаполнение   ======================*/

void Matrix::fullFillMatrix(double value)
{
	if (!Arr)
		throw std::logic_error("Matrix not initialized");

	for (size_t i = 0; i < row; i++)
		for (size_t j = 0; j < column; j++)
			Arr[i][j] = value;
}

void Matrix::onesMatrix()
{
	fullFillMatrix(1);
}

void Matrix::randomFill()
{
	if (!Arr)
		throw std::logic_error("Matrix not initialized");

	time_t t = time(nullptr);  // явное использование
	srand(static_cast<unsigned>(t));

	for (size_t i = 0; i < row; i++)
	{
		for (size_t j = 0; j < column; j++)
		{
			Arr[i][j] = rand() % 10;
		}
	}
}

/*======================   Операторы умножения и деления   ======================*/

Matrix Matrix::operator*(const double second_multiplier) const noexcept
{
	Matrix temp(row, column);

	for (size_t i = 0; i < row; i++)
	{
		for (size_t j = 0; j < column; j++)
			temp.Arr[i][j] = Arr[i][j] * second_multiplier;
	}

	return temp;
}

Matrix Matrix::operator/(double divider) const
{
	if (divider == 0)
		throw std::domain_error("Division by zero is not allowed");

	Matrix temp(row, column);

	for (size_t i = 0; i < row; i++)
	{
		for (size_t j = 0; j < column; j++)
			temp.Arr[i][j] = Arr[i][j] / divider;
	}

	return temp;
}

Matrix Matrix::operator*(const Matrix& second_multiplier) const
{
	if (column != second_multiplier.row)
		throw std::invalid_argument("Matrix multiplication: column count of first matrix (" +
			std::to_string(column) + ") must match row count of second matrix (" +
			std::to_string(second_multiplier.row) + ")");

	Matrix first_multiplier(row, second_multiplier.column);

	for (size_t i = 0; i < row; i++)
	{
		for (size_t j = 0; j < first_multiplier.column; j++)
		{
			double sum = 0;
			for (size_t k = 0; k < column; k++)
			{
				sum += Arr[i][k] * second_multiplier.Arr[k][j];
			}
			first_multiplier.Arr[i][j] = sum;
		}
	}
	return first_multiplier;
}

/*======================   Функции Линейной Алгебры   ======================*/

Matrix Matrix::transpose() const noexcept
{
	Matrix temp(column, row);

	for (size_t i = 0; i < row; i++)
		for (size_t j = 0; j < column; j++)
			temp.Arr[j][i] = Arr[i][j];

	return temp;
}

Matrix& Matrix::swap(size_t first_row, size_t second_row)
{
	if (first_row >= row || second_row >= row)
		throw std::out_of_range("Index out of range");;

	double* temp = Arr[first_row];
	Arr[first_row] = Arr[second_row];
	Arr[second_row] = temp;

	swap_count++;

	return *this;
}

Matrix Matrix::triangular() const
{
	if (row != column)
		throw std::domain_error("Matrix must be square for triangular form");
	if (!Arr)
		throw std::logic_error("Matrix memory not allocated");

	Matrix temp = *this;
	temp.swap_count = 0;

	for (size_t con = 0; con < row - 1; con++)
	{
		if (temp.Arr[con][con] == 0)
		{
			size_t swap_row = con + 1;


			while (swap_row < row && temp.Arr[swap_row][con] == 0)
			{
				swap_row++;
			}

			if (swap_row == row)
			{

				continue;
			}

			temp.swap(con, swap_row);
		}


		for (size_t i = con + 1; i < row; i++)
		{
			if (temp.Arr[con][con] == 0)
			{
				continue;
			}

			double k = temp.Arr[i][con] / temp.Arr[con][con];

			for (size_t j = con; j < column; j++)
			{
				temp.Arr[i][j] -= temp.Arr[con][j] * k;

				if (temp.Arr[i][j] < 1e-9 && temp.Arr[i][j]> -1e-9)
					temp.Arr[i][j] = 0;
			}
		}
	}
	return temp;
}

double Matrix::determinant() const
{
	if (row != column)
		throw std::domain_error("Matrix must be square for triangular form");

	Matrix temp = this->triangular();

	double det = 1;

	for (size_t i = 0; i < temp.row; i++)
		det *= temp.Arr[i][i];

	if (temp.swap_count % 2 != 0)
		det = -det;

	return det;
}

Matrix Matrix::inverse() const
{
	if (row != column)
		throw std::domain_error("Matrix must be square for triangular form");

	double det = this->determinant();
	if (std::abs(det) < 1e-10)
		throw std::runtime_error("Matrix is singular (determinant is zero), cannot compute inverse");

	Matrix original = *this;
	Matrix inverse(row, column);

	for (size_t i = 0; i < row; i++) {
		for (size_t j = 0; j < column; j++) {
			inverse.Arr[i][j] = (i == j) ? 1.0 : 0.0;
		}
	}

	// Прямой ход метода Гаусса
	for (size_t i = 0; i < row; i++) {
		// Поиск строки для замены, если текущий диагональный элемент нулевой
		if (std::abs(original.Arr[i][i]) < 1e-10) {
			size_t swap_row = i + 1;
			while (swap_row < row && std::abs(original.Arr[swap_row][i]) < 1e-10) {
				swap_row++;
			}

			if (swap_row == row) {
				throw std::runtime_error("Matrix is singular, cannot compute inverse");
			}

			original.swap(i, swap_row);
			inverse.swap(i, swap_row);
		}

		// Нормализация текущей строки
		double diag = original.Arr[i][i];
		for (size_t j = 0; j < column; j++) {
			original.Arr[i][j] /= diag;
			inverse.Arr[i][j] /= diag;
		}

		// Обнуление элементов ниже диагонали
		for (size_t k = i + 1; k < row; k++) {
			double factor = original.Arr[k][i];
			for (size_t j = 0; j < column; j++) {
				original.Arr[k][j] -= factor * original.Arr[i][j];
				inverse.Arr[k][j] -= factor * inverse.Arr[i][j];
			}
		}
	}

	// Обратный ход метода
	for (size_t i = row; i-- > 0;) {
		for (size_t k = i; k-- > 0;) {
			double factor = original.Arr[k][i];
			for (size_t j = 0; j < column; j++) {
				original.Arr[k][j] -= factor * original.Arr[i][j];
				inverse.Arr[k][j] -= factor * inverse.Arr[i][j];
			}
		}
	}

	return inverse;
}

/*======================   Get/Set   ======================*/

size_t Matrix::getRow() const noexcept
{
	return row;
}

size_t Matrix::getColumn() const noexcept
{
	return column;
}

void Matrix::setElement(size_t row, size_t column, double var)
{
	if (row >= this->row || column >= this->column)
		throw std::out_of_range("Index out of range");

	Arr[row][column] = var;
}

double Matrix::getElement(size_t row, size_t column) const
{
	if (row >= this->row || column >= this->column)
		throw std::out_of_range("Index out of range");

	return Arr[row][column];
}

/*======================   Print   ======================*/

void Matrix::printConsole() const
{
	if (!Arr)
		throw std::logic_error("Matrix memory not allocated");

	for (size_t i = 0; i < row; i++)
	{
		for (size_t j = 0; j < column; j++)
		{
			std::cout << Arr[i][j] << '\t';
		}
		std::cout << '\n';
	}
}

void Matrix::printTXT(std::string file_name) const
{
	std::ofstream TXT(file_name + ".txt");

	for (size_t i = 0; i < row; i++)
	{
		for (size_t j = 0; j < column; j++)
		{
			TXT << Arr[i][j] << '\t';
		}
		TXT << '\n';
	}
	TXT << '\n';
	TXT.close();
}

void Matrix::printCSV(std::string file_name) const
{
	std::ofstream CSV(file_name + ".csv");

	for (size_t i = 0; i < row; i++)
	{
		for (size_t j = 0; j < column; j++)
		{
			CSV << Arr[i][j] << ';';
		}
		CSV << '\n';
	}
	CSV << '\n';
	CSV.close();
}

/*======================   Read   ======================*/

double stringToDouble(const std::string& str)
{
	return std::stod(str);;
}

Matrix readFile(std::string file_name, file_type type)
{
	std::string full_file_name = file_name + ((type == TXT) ? ".txt" : ".csv");

	std::ifstream input(full_file_name);

	if (!input.is_open())
		throw std::runtime_error("Cannot open file: " + full_file_name);

	int row = 0, col = 0, max_col = 0;
	std::string line;

	while (std::getline(input, line))
	{
		row++;
		std::stringstream ss(line);
		std::string cell;
		int current_col = 0;

		char delimiter = (type == CSV) ? ';' : '\t';

		while (std::getline(ss, cell, delimiter))
		{
			if (!cell.empty())
				current_col++;
		}

		if (current_col > max_col)
			max_col = current_col;
	}

	row --;

	col = max_col;

	if (row == 0 || col == 0)
		throw std::runtime_error("File is empty or has invalid format");

	input.clear();
	input.seekg(0);

	Matrix result(row, col);

	int current_row = 0;

	while (std::getline(input, line))
	{
		std::stringstream ss(line);
		std::string cell;
		int current_col = 0;

		char delimiter = (type == CSV) ? ';' : '\t';

		while (std::getline(ss, cell, delimiter))
		{
			if (!cell.empty())
			{
				result.setElement(current_row, current_col, stringToDouble(cell));
				current_col++;
			}
		}

		current_row++;
	}

	input.close();

	return result;
}
} // OOP_Lab