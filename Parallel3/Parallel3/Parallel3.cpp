#include <iostream>
#include <omp.h>
using namespace std;
int main()
{
	const int PAD = 8;
	long steps = 100000;
	double pi = 0.0, step;
	step = 1.0 / (double)steps;
	double sum[100][PAD];
	int numOfThreads = 10;
	
#pragma omp parallel
	{
		int id = omp_get_thread_num();
		if (id == 0) {
			numOfThreads = omp_get_num_threads();
		}
		sum[id][0] = 0.0;
		for (int i = id; i < steps; i += numOfThreads)
		{
			double x = (i + 0.5) * step;
			sum[id][0] += 4.0 / (1.0 + x * x);
		}
	}

	for (int i = 0; i < numOfThreads; i++)
	{
		pi += sum[i][0] * step;
	}
	cout << "Eleminate false sharing by padding the sum array" << endl;
	cout << "The value of PI :  " << pi << endl;
	return 0;

}