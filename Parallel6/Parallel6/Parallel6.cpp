
#include <iostream>
#include <omp.h>
using namespace std;
int main()
{
	long steps = 100000;
	double pi = 0.0, step,sum=0.0;
	step = 1.0 / (double)steps;
	int numOfThreads = 10;
	int maxThreads = omp_get_max_threads();

#pragma omp parallel num_threads(maxThreads)
	{
		double x;
#pragma omp for reduction(+:sum)
		for (int i = 0; i < steps; i++)
		{
			x = (i + 0.5) * step;
			sum = sum + 4.0 / (1.0 + x * x);
		}
	
	}
	pi = step * sum;

	cout << "Work Sharing using Parallel for and reduction " << endl;
	cout << "The value of PI :  " << pi << endl;
	return 0;

}