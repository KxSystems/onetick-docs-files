#include "stdlib.h"
#include "string.h"
#include "ud_classes.h"

SimpleMatrix::SimpleMatrix(int num_rows, int num_columns):num_rows(num_rows),num_columns(num_columns),buffer(NULL)
{
	this->buffer=new double[this->num_rows*this->num_columns];
	memset(this->buffer, 0, sizeof(double)*this->num_rows*this->num_columns);
}
SimpleMatrix::~SimpleMatrix(void)
{
	delete []this->buffer;
}
int SimpleMatrix::rows(void) const
{
	return this->num_rows;
}
int SimpleMatrix::cols(void) const
{
	return this->num_columns;
}
void SimpleMatrix::resize(int num_rows_param, int num_columns_param)
{
	int new_size=num_rows_param*num_columns_param;
	double *new_buffer=new double[new_size];	
	memset(new_buffer, 0, sizeof(double)*new_size);
	int num_rows_to_copy=(this->num_rows < num_rows_param)?this->num_rows:num_rows_param;
	int num_columns_to_copy=(this->num_columns < num_columns_param)?this->num_columns:num_columns_param;
	for (int i=0;i<num_rows_to_copy;++i)
	{
		for (int j=0;j<num_columns_to_copy;++j)
		{
			new_buffer[i*num_columns_param+j]=this->buffer[i*this->num_columns+j];
		}
	}
	double *tmp_buffer=this->buffer;
	this->buffer=new_buffer;
	delete []tmp_buffer;
	this->num_rows=num_rows_param;
	this->num_columns=num_columns_param;
}
void SimpleMatrix::scale(double scale)
{
	for (int i=0;i<this->num_rows;++i)
	{
		for (int j=0;j<this->num_columns;++j)
		{
			this->buffer[i*this->num_columns+j]*=scale;
		}
	}
}
void SimpleMatrix::copy(const SimpleMatrix&  other)
{
	int num_rows_to_copy=(this->num_rows < other.num_rows)?this->num_rows:other.num_rows;
	int num_columns_to_copy=(this->num_columns < other.num_columns)?this->num_columns:other.num_columns;
	for (int i=0;i<num_rows_to_copy;++i)
	{
		for (int j=0;j<num_columns_to_copy;++j)
		{
			this->buffer[i*this->num_columns+j]=other.buffer[i*other.num_columns+j];
		}
	}
}
void SimpleMatrix::fill(double val)
{
	for (int i=0;i<this->num_rows;++i)
	{
		for (int j=0;j<this->num_columns;++j)
		{
			this->buffer[i*this->num_columns+j]=val;
		}
	}
}
double SimpleMatrix::get_value(int row, int column) const
{
	return this->buffer[row*this->num_columns+column];
}
void SimpleMatrix::set_value(int row, int column, double val)
{
	this->buffer[row*this->num_columns+column]=val;
}

 void SimpleMatrix::add( const SimpleMatrix &rhs) {

		if ( this->rows() != rhs.rows() || this->cols() != rhs.cols() )
			throw("SimpleMax::left and right not the same dimension");

		int num_rows=this->rows();	
		int num_columns=this->cols();	
		for (int i=0;i<num_rows;++i)
			for (int j=0;j<num_columns;++j)
				this->set_value(i,j,this->get_value(i,j)+rhs.get_value(i,j));
}


void SimpleMatrix::mul(const SimpleMatrix &rhs) {
		if ( this->cols() != rhs.rows() )
			throw("SimpleMax::operator * left matrix col number does not equal right matrix row number");

		int tRows=this->rows();	
		int tCols=rhs.cols();
		double tmp;
		SimpleMatrix outputMatrix(tRows, tCols);
		for (int i=0;i<tRows;++i)
			for (int j=0;j<tCols;++j) {
				tmp=0;
				for (int k=0;k<this->cols();++k) {
					//double l=get_value(i,k);
					//double r=rhs.get_value(k,j);
					tmp+=this->get_value(i,k)*rhs.get_value(k,j);
				}	
				outputMatrix.set_value(i,j,tmp);
			}
		this->resize(tRows,tCols);
		this->copy(outputMatrix);
}

void SimpleMatrix::transpose() {
		int tRows=this->rows();	
		int tCols=this->cols();
		double tmp;
		SimpleMatrix outputMatrix(tCols, tRows);
		for (int i=0;i<tRows;++i)
			for (int j=0;j<tCols;++j) {
				tmp=this->get_value(i,j);
				outputMatrix.set_value(j,i,tmp);
			}
		this->resize(tCols,tRows);
		this->copy(outputMatrix);
}
