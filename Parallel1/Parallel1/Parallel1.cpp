#include <iostream>
#include <omp.h>
using namespace std;
int main()
{
	int numOfThreads = omp_get_max_threads();

#pragma omp parallel num_threads(numOfThreads)
	{
#pragma omp critical
		{
			int threadID = omp_get_thread_num();
			cout << "Hello from thread " << threadID << endl;
		}
	}
	return 0;
}
