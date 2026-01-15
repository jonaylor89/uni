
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

// #include <pthread.h>
#include <mpi.h>

using namespace std;

typedef struct _City
{
    int id;
    float x;
    float y;
} City;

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

    for(int i = 0; i < length; i++)
    {
        if(parent[i] == root)
        {
            preorderTraversal(parent, hasTravered, distances, length, i, path, cost);
        }
    }
}

int least(double** distances, int c, bool* visited, int length, double* cost)
{
    double kmin;
    int nc = 99999;
    double min = 99999;

    for(int i = 0; i < length; i++)
    {
        if((distances[c][i] != 0) && (visited[i] == false))
        {
            if(distances[c][i] + distances[i][c] < min)
            {
                min = distances[i][0] + distances[c][i];
                kmin = distances[c][i];
                nc = i;
            }
        }
    }

    if(min != 99999)
    {
        (*cost) += kmin;
    }

    return nc;
}

int paraLeast(double** distances, int c, bool* visited, int length, double* cost)
{
  double kmin;
    int nc = 99999;
    double min = 99999;

    #pragma omp parallel for
    for(int i = 0; i < length; i++)
    {
        if((distances[c][i] != 0) && (visited[i] == false))
        {
            if(distances[c][i] + distances[i][c] < min)
            {
                min = distances[i][0] + distances[c][i];
                kmin = distances[c][i];
                nc = i;
            }
        }
    }

    if(min != 99999)
    {
        (*cost) += kmin;
    }

    return nc;
}


int TSP_Serial_DP(double** distances, int length, vector<int>* path, double* cost, int city, bool* visited)
{  

    int ncity;

    visited[city] = true;
    path->push_back(city+1);

    ncity = least(distances, city, visited, length, cost);

    if(ncity == 99999)
    {
        ncity = 0;
        (*cost) += distances[city][ncity];

        return 0;
    }

    TSP_Serial_DP(distances, length, path, cost, ncity, visited);

    return 0;
}

int TSP_Threaded_DP(double** distances, int length, vector<int>* path, double* cost, int city, bool* visited)
{
    int ncity;

    visited[city] = true;
    path->push_back(city+1);

    ncity = paraLeast(distances, city, visited, length, cost);

    if(ncity == 99999)
    {
        ncity = 0;
        (*cost) += distances[city][ncity];

        return 0;
    }

    TSP_Serial_DP(distances, length, path, cost, ncity, visited);

    return 0;
}

int TSP_MPI_DP(double** distances, int length, vector<int>* path, double* cost, int city, bool* visited)
{
    int ncity;

    visited[city] = true;
    path->push_back(city+1);

    ncity = least(distances, city, visited, length, cost);

    if(ncity == 99999)
    {
        ncity = 0;
        (*cost) += distances[city][ncity];

        return 0;
    }

    TSP_Serial_DP(distances, length, path, cost, ncity, visited);

    return 0;
}

int TSP_Serial_EMST(double** distances, int length, vector<int>* path, double* cost)
{

    int parent[length];
    int key[length];
    bool mstSet[length];

   for(int i = 0; i < length; i++)
   {
       key[i] = INT_MAX;
       mstSet[i] = false;
   }

   key[0] = 0;
   parent[0] = -1;
   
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

int TSP_Threaded_EMST(double** distances, int length, vector<int>* path, double* cost)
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

   #pragma omp parallel for
    for(int i = 0; i < length; i++)
    {
        hasTravered[i] = false;
    }

    preorderTraversal(parent, hasTravered, distances, length, 0, path, cost);

    return 0;
}

int TSP_MPI_EMST(double** distances, int length, vector<int>* path, double* cost)
{
    int parent[length];
    int key[length];
    bool mstSet[length];

   for(int i = 0; i < length; i++)
   {
       key[i] = INT_MAX;
       mstSet[i] = false;
   }

   key[0] = 0;
   parent[0] = -1;
   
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

int main(int argc, char** argv)
{

    int rank;
    int size;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Read in from stdin the cities
    float x;
    float y;
    int id = 0;
    vector<City> cities;
    while(cin >> x >> y)
    {
        City city;
        city.id = id;
        city.x = x;
        city.y = y;
        cities.push_back(city);
        id++;
    }

    int numCities = cities.size();

    // Compute the distance matrix
    double** distances;
    int err = computeDistanceMatrix(cities, numCities, &distances);
    if(err != 0)
    {
        cout << "[ERROR] computeDistanceMatrix failed" << endl;
        return err;
    }
    /*
    for(int i = 0; i < numCities; i++)
    {
        for(int j = 0; j < numCities; j++)
        {
            cout << i << " " << j << " " << distances[i][j] << endl;
        }
    }
    */
    // Run the Algo(s)
    struct timespec start, end;
    uint64_t diff;

    vector<int> path;
    double cost = 0.0;

    bool *visited = new bool[numCities];

    if(rank == 0)
    {
        cout << "***************************************************************************" << endl;

        cost = 0.0;
        path.clear();
        clock_gettime(CLOCK_MONOTONIC_RAW, &start); 
        err = TSP_Serial_EMST(distances, numCities, &path, &cost);
        if(err != 0)
        {
            cout << "[ERROR] TSP_Seral_EMST failed" << endl;
            return err;
        }
        clock_gettime(CLOCK_MONOTONIC_RAW, &end); 
        diff = (1000000000L * (end.tv_sec - start.tv_sec) + end.tv_nsec - start.tv_nsec) / 1e6;

        cout << "TSP Serial EMST Cost: " << cost << endl;
        cout << "TSP Serial EMST Path:";
        for(int i = 0; i < path.size(); i++)
        {
            // cout << " " << path[i];
        }
        cout << endl;
        cout << "TSP Serial EMST Time: " << diff << "ms" << endl;

        cout << "***************************************************************************" << endl;

        cost = 0.0;
        path.clear();
        clock_gettime(CLOCK_MONOTONIC_RAW, &start); 
        err = TSP_Threaded_EMST(distances, numCities, &path, &cost);
        if(err != 0)
        {
            cout << "[ERROR] TSP_Threaded_EMST failed" << endl;
            return err;
        }
        clock_gettime(CLOCK_MONOTONIC_RAW, &end); 
        diff = (1000000000L * (end.tv_sec - start.tv_sec) + end.tv_nsec - start.tv_nsec) / 1e6;

        cout << "TSP Threaded EMST Cost: " << cost << endl;
        cout << "TSP Threaded EMST Path:";
        for(int i = 0; i < path.size(); i++)
        {
            // cout << " " << path[i];
        }
        cout << endl;
        cout << "TSP Threaded EMST Time: " << diff << "ms" << endl;


        cout << "***************************************************************************" << endl;

        cost = 0.0;
        path.clear();
        clock_gettime(CLOCK_MONOTONIC_RAW, &start); 

        err = TSP_MPI_EMST(distances, numCities, &path, &cost);
        if(err != 0)
        {
            cout << "[ERROR] TSP_MPI_EMST failed" << endl;
            return err;
        }
        clock_gettime(CLOCK_MONOTONIC_RAW, &end); 
        diff = (1000000000L * (end.tv_sec - start.tv_sec) + end.tv_nsec - start.tv_nsec) / 1e6;

        cout << "TSP MPI EMST Cost: " << cost << endl;
        cout << "TSP MPI EMST Path:";
        for(int i = 0; i < path.size(); i++)
        {
            // cout << " " << path[i];
        }
        cout << endl;
        cout << "TSP MPI EMST Time: " << diff << "ms" << endl;


        cout << "***************************************************************************" << endl;

        path.clear();
        cost = 0.0;
        fill(visited, visited + numCities, false);

        clock_gettime(CLOCK_MONOTONIC_RAW, &start); 
        err = TSP_Serial_DP(distances, numCities, &path, &cost, 0, visited);
        if(err != 0)
        {
            cout << "[ERROR] TSP_Seral_DP failed" << endl;
            return err;
        }
        clock_gettime(CLOCK_MONOTONIC_RAW, &end); 
        diff = (1000000000L * (end.tv_sec - start.tv_sec) + end.tv_nsec - start.tv_nsec) / 1e6;

        cout << "TSP Serial DP Cost: " << cost << endl;
        cout << "TSP Serial DP Path:";
        for(int i = 0; i < path.size(); i++)
        {
            // cout << " " << path[i];
        }
        cout << endl;
        cout << "TSP Serial DP: " << diff << "ms" << endl;

        cout << "***************************************************************************" << endl;

        path.clear();
        cost = 0.0;
        fill(visited, visited + numCities, false);

        clock_gettime(CLOCK_MONOTONIC_RAW, &start); 
        err = TSP_Threaded_DP(distances, numCities, &path, &cost, 0, visited);
        if(err != 0)
        {
            cout << "[ERROR] TSP_Threaded_DP failed" << endl;
            return err;
        }
        clock_gettime(CLOCK_MONOTONIC_RAW, &end); 
        diff = (1000000000L * (end.tv_sec - start.tv_sec) + end.tv_nsec - start.tv_nsec) / 1e6;

        cout << "TSP Threaded DP Cost: " << cost << endl;
        cout << "TSP Threaded DP Path:";
        for(int i = 0; i < path.size(); i++)
        {
            // cout << " " << path[i];
        }
        cout << endl;
        cout << "TSP Threaded DP: " << diff << "ms" << endl;

        cout << "***************************************************************************" << endl;

        path.clear();
        cost = 0.0;
        fill(visited, visited + numCities, false);

        clock_gettime(CLOCK_MONOTONIC_RAW, &start); 

        err = TSP_MPI_DP(distances, numCities, &path, &cost, 0, visited);
        if(err != 0)
        {
            // cout << "[ERROR] TSP_MPI_DP failed" << endl;
            return err;
        }
        clock_gettime(CLOCK_MONOTONIC_RAW, &end); 
        diff = (1000000000L * (end.tv_sec - start.tv_sec) + end.tv_nsec - start.tv_nsec) / 1e6;

        cout << "TSP MPI DP Cost: " << cost << endl;
        cout << "TSP MPI DP Path:";
        for(int i = 0; i < path.size(); i++)
        {
            // cout << " " << path[i];
        }
        cout << endl;
        cout << "TSP MPI DP: " << diff << "ms" << endl;

        cout << "***************************************************************************" << endl;
    }
    MPI_Barrier(MPI_COMM_WORLD);

    free(distances);

    MPI_Finalize();

    return 0;
}