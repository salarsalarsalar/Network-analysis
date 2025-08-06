#pragma once
//19i-0600_19i-1716
//Atif Munir and Salar Ahmed
//Data structure Project
//Graphs Implementation

//#include "Graph.h"
#include "GraphArray.h"
#include "List.h"
#include <string>

class ProjectGraph 
{
	bool directed;
	
	

	GraphArray<List<int>*> vertices;

public:

	void addVertex(int _data);
	int size();
	void addEdge(int _firstVertex, int _secondVertex, bool directed = false);
	void displayVertices();

	ProjectGraph(bool isdirected = false);
	~ProjectGraph();
	bool isDirected();
	void setDirected(bool value) { directed = value; }
	void executeSequence();


	
	// First Set of TASKS
	void numberOfNodes();
	void numberOfEdges();
	void numberOfSourceNodes();
	void numberOfSinkNodes();
	void numberOfIsolatedNodes();
	void numberOfBridgeEdges();
	void numberOfArticulationNodes();
	void shortestPathDist();

	// Second Set of Tasks
	void inDegreeDist();
	void outDegreeDist();

	// Third Set of Tasks
	void SCC();
	void WCC();

private:
	int getOutDegree(int vertex);
	int getInDegree(int vertex);

	enum State { NotVisited, Discovered, Explored };
	struct attribStruct {
		int node;
		State vstate = NotVisited;
		int parent = -1;
		int discoverTime = 0;
		int exploredTime = 0;
		int low = 0;
	};
	void DFS_Bridges(List<attribStruct>* vAttrib, attribStruct* vertex, int& timeCount, int& count);
	void DFS_ArticulationNodes(List<attribStruct>* vAttrib, attribStruct* vertex, int& timeCount, int& count);

	void calculateDistribution(int* degree);
	
	
	List<int>* BFS(int s);
	List<int>* InAlgo(int s);
	List<int>* OutAlgo(int s);
	List<int>* Intersection(List<int>* In, List<int>* Out);
	void printUniqueArrays(List<List<int>*>* array, bool SCC);
	
	
	List<int>* calculatePath(unsigned int** p, int i, int j);
	int calculateDiameter(unsigned int** distance);

	


};


