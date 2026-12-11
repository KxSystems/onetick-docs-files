
class SimpleMatrix
{
	double *buffer;
	int num_rows;
	int num_columns;

	public:

	SimpleMatrix(int num_rows, int num_columns);
	~SimpleMatrix(void);
	int rows(void) const;
	int cols(void) const;
	void resize(int num_rows, int num_columns);
	void scale(double scale);
	void copy(const SimpleMatrix&  other);
	void fill(double val);
	double get_value(int row, int column) const;
	void set_value(int row, int column, double val);
	void add(const SimpleMatrix &rhs);
	void mul(const SimpleMatrix &rhs);
	void transpose();
};
