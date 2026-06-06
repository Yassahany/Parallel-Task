
#include <mpi.h>
#include <iostream>


using namespace std;

int main(int argc, char** argv) {

	int rank, procs_num;
	MPI_Init(&argc, &argv);
	MPI_Comm_size(MPI_COMM_WORLD, &procs_num);
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	cout << "Hello YYY from process " << rank <<" of "<< procs_num << " processes.\n";
	MPI_Finalize();
	return 0;

}