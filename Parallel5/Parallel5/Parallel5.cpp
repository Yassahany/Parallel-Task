
#include <iostream>
#include <omp.h>
using namespace std;
int main()
{
	long steps = 100000;
	double pi = 0.0, step;
	step = 1.0 / (double)steps;
	int numOfThreads = 10;
	int maxThreads = omp_get_max_threads();

#pragma omp parallel num_threads(maxThreads)
	{
		int id = omp_get_thread_num();
		if (id == 0) {
			numOfThreads = omp_get_num_threads();
		}
		double sum = 0.0;
		for (int i = id; i < steps; i += numOfThreads)
		{
			double x = (i + 0.5) * step;
			sum += 4.0 / (1.0 + x * x);
		}
		sum *= step;
#pragma omp atomic
		pi += sum;
	}


	cout << "Eleminate false sharing using Atomic " << endl;
	cout << "The value of PI :  " << pi << endl;
	return 0;

}