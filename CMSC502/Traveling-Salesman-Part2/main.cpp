
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include <float.h>
#include <math.h>
#include <iostream>
#include <cstdlib>
#include <climits>
#include <string>
#include <vector>

#include <mpi.h>

using namespace std;

typedef struct _City
{
    int id;
    float x;
    float y;
} City;

double euclideanDistance(City c1, City c2)
{
    return sqrt(
        pow(c1.x - c2.x, 2) +
        pow(c1.y - c2.y, 2)
    );
}

int computeDistanceMatrix(vector<City> cities, int length, double*** distances)
{

    *distances = (double**)malloc(length * sizeof(double*));
    if(*distances == NULL)
    {
        return -1;
    }

    for(int i = 0; i < length; i++)
    {
        (*distances)[i] = (double*)malloc(length * sizeof(double));
        if((*distances)[i] == NULL)
        {
            return -1;
        }

        for(int j = 0; j < length; j++)
        {
            (*distances)[i][j] = 0.0;
        }
    }

    for(int i = 0; i < length; i++)
    {
        for(int j = 0; j < length; j++)
        {
            (*distances)[i][j] = euclideanDistance(cities[i], cities[j]);
        }
    }
    return 0;
}

int minKey(int* key, bool* mstSet, int length)
{
    int min = INT_MAX;
    int min_index;

    for(int v = 0; v < length; v++)
    {
        if(mstSet[v] == false && key[v] < min)
        {
            min = key[v];
            min_index = v;
        }
    }

    return min_index;
}

int generateCities(int numOfCities, int xlowerBound, int xupperBound, int ydistanceThreshold, int startIdx, vector<City> *cities)
{
    float x;
    float y;
    for(int i = 0; i < numOfCities; i++)
    {
        City city;
        city.id = startIdx + i;
        city.x = rand() % (xupperBound - xlowerBound) + xlowerBound;
        city.y = rand() % ydistanceThreshold;
        cities->push_back(city);
    }

    return 0;
}

void preorderTraversal(int* parent, bool* hasTravered, double** distances, int length, int root, vector<int>* path, double* cost)
{

    if(hasTravered[root] == false)
    {

        if(root != 0)
        {
            (*cost) += distances[(*path)[path->size() - 1]][root];
        }
        hasTravered[root] = true;
        path->push_back(root);
    }

    #pragma openmp parallel for
    for(int i = 0; i < length; i++)
    {
        if(parent[i] == root)
        {
            preorderTraversal(parent, hasTravered, distances, length, i, path, cost);
        }
    }
}

int EMST(double** distances, int length, vector<int>* path, double* cost)
{

    int parent[length];
    int key[length];
    bool mstSet[length];

   #pragma omp parallel for
   for(int i = 0; i < length; i++)
   {
       key[i] = INT_MAX;
       mstSet[i] = false;
   }

   key[0] = 0;
   parent[0] = -1;
   
   #pragma omp parallel for
   for(int count = 0; count < length - 1; count++)
   {

        int u = minKey(key, mstSet, length);

        mstSet[u] = true;

        for(int v = 0; v < length; v++)
        {
            if(distances[u][v] && mstSet[v] == false && distances[u][v] < key[v])
            {
                parent[v] = u;
                key[v] = distances[u][v];
            }
        }
   }
        
    bool hasTravered[length];
    for(int i = 0; i < length; i++)
    {
        hasTravered[i] = false;
    }
    preorderTraversal(parent, hasTravered, distances, length, 0, path, cost);

    return 0;
}

int swapCost(City a, City b, City c, City d)
{
    // (u`−vr)+(ur−v`)−(u`−v`)−(ur−vr)

    return (
        euclideanDistance(a, d) +
        euclideanDistance(c, b) -
        euclideanDistance(a, b) -
        euclideanDistance(c, d) 
    );
}

vector<int> swapEdges(vector<int> L, vector<int> R, int a, int b, int c, int d)
{

    vector<int> mergedGraph;

    int lIdx = 0;
    int rIdx = 0;

    // Go through L until a is found
    while(L[lIdx] != a)
    {

        mergedGraph.push_back(L[lIdx]);

        if(lIdx >= L.size())
        {
            lIdx = 0;
        } 
        else {
            lIdx++;
        }
    }

    mergedGraph.push_back(a);
    if(lIdx >= L.size())
    {
        lIdx = 0;
    } 
    else {
        lIdx++;
    }


    // Put c after it
    mergedGraph.push_back(c);

    // Start adding elements of R starting at c until d
    while(R[rIdx] != c)
    {
        if(rIdx >= R.size())
        {
            rIdx = 0;
        } 
        else {
            rIdx++;
        }
    }

    while(R[rIdx] != d)
    {

        mergedGraph.push_back(R[rIdx]);

        if(rIdx >= R.size())
        {
            rIdx = 0;
        } 
        else {
            rIdx++;
        }
    }
    mergedGraph.push_back(d);

    // Add b 
    mergedGraph.push_back(b);

    // go through L starting at b until you get to a
    while(L[lIdx] != b)
    {
        if(lIdx >= L.size())
        {
            lIdx = 0;
        } 
        else {
            lIdx++;
        }
    }

    while(L[lIdx] != a)
    {

        mergedGraph.push_back(L[lIdx]);

        if(lIdx >= L.size())
        {
            lIdx = 0;
        } 
        else {
            lIdx++;
        }
    }

    return mergedGraph;
}

vector<int> combineGraphs(vector<int> R, vector<int> L)
{

    int a = R[0];
    int b = R[1];

    int c = L[0];
    int d = L[1];

    return swapEdges(L, R, a, b, c, d);
}

vector<int> TSP_Improved(int numOfCities, int distanceThreshold, double *cost)
{

    int err;

    int rank;
    int size;

    int portion;
    int citiesPerPartition;
    int startIdxForPartition;
    double lowerBound;
    double upperBound;

    vector<City> cities;
    double** distances;

    vector<int> path;

    MPI_Request reqs[4];
    MPI_Status stats[4];

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    srand (time(NULL));

    citiesPerPartition = numOfCities / size;
    startIdxForPartition = citiesPerPartition * rank;
    if(numOfCities % size < rank)
    {
        citiesPerPartition++;
    }

    portion = ceil( (float)distanceThreshold / (float)(size));
    lowerBound = (rank) * portion;
    upperBound = ((rank + 1) * portion) > distanceThreshold ? distanceThreshold : ((rank + 1) * portion); // min()

    generateCities(citiesPerPartition, lowerBound, upperBound, distanceThreshold, startIdxForPartition, &cities);

    computeDistanceMatrix(cities, citiesPerPartition, &distances);

    EMST(distances, citiesPerPartition, &path, cost);

    MPI_Barrier(MPI_COMM_WORLD); // Wait for all TSP subproblems to finish

    free(distances);

    if(rank == 0)
    {

        if(size > 1) 
        {
            for(int i = 1; i < size-1; i++)
            {
                int pathArray[] = {0};
                int citiesID[] = {0};
                int citiesX[] = {0};
                int citiesY[] = {0};

                vector<int> newGraph;

                MPI_Recv(pathArray, 1, MPI_INT, i, 0, MPI_COMM_WORLD, &stats[0]);
                MPI_Recv(citiesID, 1, MPI_INT, i, 1, MPI_COMM_WORLD,&stats[1]);
                MPI_Recv(citiesX, 1, MPI_INT, i, 2, MPI_COMM_WORLD, &stats[2]);
                MPI_Recv(citiesY, 1, MPI_INT, i, 3, MPI_COMM_WORLD, &stats[3]);

                path = combineGraphs(path, newGraph);
            }
        }

        return path;
    }
    else
    {
        int pathArray[] = {0};
        int citiesID[] = {0};
        int citiesX[] = {0};
        int citiesY[] = {0};

        MPI_Send(pathArray, 1, MPI_INT, 0, 0, MPI_COMM_WORLD); 
        MPI_Send(citiesID, 1, MPI_INT, 0, 1, MPI_COMM_WORLD);
        MPI_Send(citiesX, 1, MPI_INT, 0, 2, MPI_COMM_WORLD);
        MPI_Send(citiesY, 1, MPI_INT, 0, 3, MPI_COMM_WORLD);

        return path;
    }
}

int main(int argc, char** argv)
{

    MPI_Init(&argc, &argv);

    if(argc < 5){
        printf("Usage: ./main numOfCities distanceThreshold -np numOfPartitions\n");
        MPI_Finalize();
        return 1;
    }

    int numOfCities;
    int distanceThreshold;

    struct timespec start, end;
    uint64_t diff;

    vector<int> path;
    double cost;

    numOfCities = atoi(argv[1]);
    distanceThreshold = atoi(argv[2]);

    clock_gettime(CLOCK_MONOTONIC_RAW, &start); 
    path = TSP_Improved(numOfCities, distanceThreshold, &cost);
    clock_gettime(CLOCK_MONOTONIC_RAW, &end); 
    diff = (1000000000L * (end.tv_sec - start.tv_sec) + end.tv_nsec - start.tv_nsec) / 1e6;

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if(rank == 0)
    {
        cout << "[INFO] TSP Cost: " << cost << endl;
        cout << "[INFO] TSP Path:";
        for(int i = 0; i < path.size(); i++)
        {
            cout << " " << path[i];
        }
        cout << endl;
        cout << "[INFO] TSP Time: " << diff << "ms" << endl;
   }

    MPI_Barrier(MPI_COMM_WORLD);

    MPI_Finalize();

    return 0;
}
