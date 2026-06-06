#include <mpi.h>
#include <iostream>

using namespace std;

 int main(int argc, char* argv[])
 {
	 int numprocs, rank, tag = 0, msg_size = 32;
	 char* buf;
	 MPI_Status status;
	 MPI_Init(&argc, &argv);
	 MPI_Comm_size(MPI_COMM_WORLD, &numprocs);
	 if (numprocs != 2) {
		 cout << "The number of processes must be two!\n" ;
		 MPI_Finalize();
		 return 0;
		
	}
	 MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	 cout << "3Y MPI process " << rank << " started " << endl;
	 
	 while (msg_size < 99999) {

		 msg_size = msg_size * 2;
		 buf = new char[msg_size];

		 if (rank == 0) {
			MPI_Send(buf, msg_size, MPI_BYTE, rank + 1, tag, MPI_COMM_WORLD);
			cout << "Message of length" << msg_size << "to process" << rank + 1 << endl;

			MPI_Recv(buf, msg_size, MPI_BYTE, rank + 1, tag, MPI_COMM_WORLD, &status);
		 }

		 if (rank == 1) {
			 MPI_Recv(buf, msg_size, MPI_BYTE, rank - 1, tag, MPI_COMM_WORLD,& status);

			 MPI_Send(buf, msg_size, MPI_BYTE, rank - 1, tag, MPI_COMM_WORLD);
			 cout << "Message of length" << msg_size << "to process" << rank - 1 << endl;
			 
		 }
		 delete []buf;
		
	}
	 MPI_Finalize();
	 }