
//19i-0600_19i-1716
//Atif Munir and Salar Ahmed
//Data structure Project
//Graphs Implementation
#include "ProjectGraph.h"
#include "Queue.h"
#include <iostream>
#include <fstream>


ProjectGraph::ProjectGraph(bool isdirected )
{
	directed = isdirected;
}

ProjectGraph::~ProjectGraph()
{
}

bool ProjectGraph::isDirected()
{
	return directed;
}


void ProjectGraph::addVertex(int _data) {
	
	
	//if (prev != nullptr && *prev == _data)
	//	return;
	//if (secondprev != nullptr && *secondprev == _data)
	//	return;

	if (vertices.get(_data) != nullptr)
		return;

	//vertices[_data] = new List<int>;
	//List<int>* edges = 
	vertices.add(_data , new List<int>);
	
}

int ProjectGraph::size() {
	return vertices.getSize();
}


void ProjectGraph::addEdge(int _firstVertex, int _secondVertex, bool directed)
{

	if (_firstVertex == _secondVertex)		// No edge for same vertices.
		return;

	if (vertices.get(_firstVertex) != nullptr && vertices.get(_secondVertex) != nullptr)		// Both vertices exist
	{

		if (!vertices.get(_firstVertex)->exists(_secondVertex))
			vertices.get(_firstVertex)->addNode(_secondVertex);

		if (!directed)
		{
			if (!vertices.get(_secondVertex)->exists(_firstVertex))
				vertices.get(_secondVertex)->addNode(_firstVertex);
		}

	}

}

void ProjectGraph::displayVertices()
{
	for (int i = 0; i < vertices.getSize(); ++i)
	{
		if (vertices.get(i) == nullptr)
			return;

		std::cout << i << std::endl;

		std::cout << "***\n";
		for (int j = 0; j < vertices.get(i)->getSize(); ++j)
			std::cout << vertices.get(i)->get(j) << " ";

		std::cout << "\n***\n";
	}

}
void ProjectGraph::executeSequence()
{
	numberOfNodes(); std::cout << std::endl;

	numberOfEdges(); std::cout << std::endl;

	numberOfSourceNodes(); std::cout << std::endl;

	numberOfSinkNodes(); std::cout << std::endl;

	numberOfIsolatedNodes(); std::cout << std::endl;

	numberOfBridgeEdges(); std::cout << std::endl;

	numberOfArticulationNodes(); std::cout << std::endl;

	//shortestPathDist(); std::cout << std::endl;

	inDegreeDist(); std::cout << std::endl;

	outDegreeDist(); std::cout << std::endl;

	SCC(); std::cout << std::endl;

	WCC(); std::cout << std::endl;
}


void ProjectGraph::numberOfNodes()
{
	int count = 0;
	for (int i = 0; i < vertices.getSize(); ++i)
		if (vertices.get(i) != nullptr)
			count++;
	std::cout << "Number of Nodes: " << count << std::endl;
}

void ProjectGraph::numberOfEdges()
{
	int sum = 0;
	for (int i = 0; i < vertices.getSize(); i++) {
		if(vertices.get(i) != nullptr)
			sum += vertices.get(i)->getSize();
	}
	if (!directed)
	std::cout << "Number of Edges: " << sum/2 << std::endl;
	else
	std::cout << "Number of Edges: " << sum << std::endl;
}


int ProjectGraph::getOutDegree(int vertex) 
{
	return vertices.get(vertex)->getSize();
}

int ProjectGraph::getInDegree(int vertex)
{
	int count = 0;
	for (int i = 0; i < vertices.getSize(); i++) {
		if (vertices.get(i) == nullptr || i == vertex)
			continue;
		
		if (vertices.get(i)->exists(vertex))
			count++;

		/*
		GraphNode<int>* v = &vertices.get(i);
		
		//if (v->graphData != vertex->graphData) {
		if (v  != vertex ) {
			for (int j = 0; j < v->edges.getSize(); j++)
			{
				if (v->edges.get(j) == vertex)
				{
					count++; break;
				}
			}
		}
		*/
	}
	return count;
}

// A vertex with zero in-degree is called a source vertex 
void ProjectGraph::numberOfSourceNodes()
{
	std::cout << "Source Nodes:\n";
	int count = 0;
	for (int i = 0; i < vertices.getSize() ; i++)
	{
		if (vertices.get(i) == nullptr)
			continue;
		//GraphNode<int>* vertex = &vertices.get(i);
		if (getInDegree(i) == 0) {
			std::cout << "vertex " << i << std::endl;	count++;
		}
	}
	std::cout << "Count: " << count << std::endl;
}
// A vertex with zero outdegree is called a sink vertex 
void ProjectGraph::numberOfSinkNodes() 
{
	std::cout << "Sink Nodes:\n";
	int count = 0;
	for (int i = 0; i < vertices.getSize(); i++) {
		//GraphNode<int>* vertex = &(vertices.get(i));
		if (vertices.get(i) == nullptr)
			continue;

		if ( getOutDegree(i) == 0) {
			std::cout << "vertex " << i << std::endl;	count++;
		}
	}
	std::cout << "Count: " << count << std::endl;
}



void ProjectGraph::numberOfIsolatedNodes()
{
	std::cout << "Isolated Nodes\n";
	int count = 0;
	for (int i = 0; i < vertices.getSize(); i++) {
		if (vertices.get(i) == nullptr)
			continue;
		if (getInDegree(i) == 0 && getOutDegree(i) == 0) {
			std::cout << "vertex " << i << std::endl;	count++;
		}
	}
	std::cout << "Count: " << count << std::endl;
}



void ProjectGraph::numberOfBridgeEdges() {

	std::cout << "Bridge Edges:\n";

	List<attribStruct>* vAttrib = new List<attribStruct>;
	int count = 0;
	for (int i = 0; i < vertices.getSize(); ++i) {
		if (vertices.get(i) == nullptr)
			continue;
		
		attribStruct att;
		att.node = i;
		vAttrib->addNode(att);
	}
	int timeCount = 0;
	for (int i = 0; i < vAttrib->getSize(); ++i) {
		attribStruct* vertex = &(vAttrib->get(i));
		if (vertex->vstate == NotVisited)
			DFS_Bridges(vAttrib, vertex, timeCount, count);
	}

	if (count == 0)
		std::cout << "None." << std::endl;

	delete vAttrib;

}

void ProjectGraph::DFS_Bridges(List<attribStruct>* vAttrib, attribStruct* vertex, int& timeCount, int& count) {

	timeCount++;
	vertex->discoverTime = timeCount;
	vertex->vstate = Discovered;
	vertex->low = vertex->discoverTime;


	for (int i = 0; i < vertices.get(vertex->node)->getSize(); ++i) {

		// Find corresponding edge node in vAttrib list
		for (int j = 0; j < vAttrib->getSize(); ++j) {
			attribStruct* v = &(vAttrib->get(j));
			if (v->node == vertices.get(vertex->node)->get(i)) {
				if (v->vstate == NotVisited) {
					v->parent = vertex->node;
					//DFS_Visit_AP(vAttrib,v,timeCount,articulationNodes);
					DFS_Bridges(vAttrib, v, timeCount, count);

					vertex->low = std::min(vertex->low, v->low);
					if (v->low > vertex->discoverTime) {
						std::cout << "(" << vertex->node << " , " << v->node << ")\n";
						count++;
					}

				}
				else if (v->node != vertex->parent && v->discoverTime < vertex->discoverTime) {
					vertex->low = std::min(vertex->low, v->discoverTime);
				}
				break;
			}
		}
	}

	vertex->vstate = Explored;
	timeCount++;
	vertex->exploredTime = timeCount;

}



void ProjectGraph::numberOfArticulationNodes() {

	std::cout << "Articulation Nodes:\n";
	
	List<attribStruct>* vAttrib = new List<attribStruct>;

	int count = 0;
	for (int i = 0; i < vertices.getSize(); ++i) {
		if (vertices.get(i) == nullptr)
			continue;
		
		attribStruct att;
		att.node = i;
		vAttrib->addNode(att);
	}
	int timeCount = 0;
	for (int i = 0; i < vAttrib->getSize(); ++i) {
		attribStruct* vertex = &(vAttrib->get(i));
		if (vertex->vstate == NotVisited)
			DFS_ArticulationNodes(vAttrib, vertex, timeCount, count);
	}

	if (count == 0)
		std::cout << "None." << std::endl;

	delete vAttrib;

}

void ProjectGraph::DFS_ArticulationNodes(List<attribStruct>* vAttrib, attribStruct* vertex, int& timeCount, int& count) {
	timeCount++;
	vertex->discoverTime = timeCount;
	vertex->vstate = Discovered;
	vertex->low = vertex->discoverTime;
	int child = 0;

	for (int i = 0; i < vertices.get(vertex->node)->getSize(); ++i) {

		// Find corresponding edge node in vAttrib list
		for (int j = 0; j < vAttrib->getSize(); ++j) {
			attribStruct* v = &(vAttrib->get(j));
			if (v->node == vertices.get(vertex->node)->get(i)) {
				if (v->vstate == NotVisited) {
					child++;
					v->parent = vertex->node;
					DFS_ArticulationNodes(vAttrib, v, timeCount, count);

					if (vertex->parent == -1 && child >= 2) {

						std::cout << vertex->node << std::endl;
						count++;
					}
					else {
						vertex->low = std::min(vertex->low, v->low);
						if (v->low >= vertex->discoverTime) {
							std::cout << vertex->node << std::endl;
							count++;
						}
					}

				}
				else if (v->node != vertex->parent && v->discoverTime < vertex->discoverTime) {
					vertex->low = std::min(vertex->low, v->discoverTime);
				}
				break;
			}
		}
	}

	vertex->vstate = Explored;
	timeCount++;
	vertex->exploredTime = timeCount;
}


//-------------------------------------------------------------------------------

void ProjectGraph::calculateDistribution(int* degree)
{
	List<int> unique;
	List<int> count;
	for (int i = 0; i < vertices.getSize(); i++) {

		if (vertices.get(i) == nullptr)
			continue;

		//int vertex = vertices.get(i).graphData;
		if (!unique.exists(degree[i])) {
			unique.addNode(degree[i]);
			count.addNode(1);

		}
		else {
			for (int j = 0; j < unique.getSize(); j++) {
				if (unique.get(j) == degree[i]) {
					int* value = &count.get(j);
					(*value)++;
					break;
				}
			}
		}

	}

	for (int j = 0; j < unique.getSize(); j++) {
		int c = count.get(j);
		
		int n = 0;
		for (int i = 0; i < vertices.getSize(); ++i)
			if (vertices.get(i) != nullptr)
				n++;

		std::cout << "P(" << unique.get(j) << ")  ->   " << c << "/" << n << " = " << float(c) / n << std::endl;
	}
}

void ProjectGraph::inDegreeDist() {
	int* degree = new int[vertices.getSize()];
	for (int i = 0; i < vertices.getSize(); i++)
	{
		if (vertices.get(i) != nullptr)
			degree[i] = getInDegree(i);
	}
	std::cout << "In Degree Distribution:\n";
	calculateDistribution(degree);
	delete[]degree;
}
void ProjectGraph::outDegreeDist() {
	int* degree = new int[vertices.getSize()];
	for (int i = 0; i < vertices.getSize(); i++)
	{
		if (vertices.get(i) != nullptr)
			degree[i] = getOutDegree(i);
	}
	std::cout << "Out Degree Distribution:\n";
	calculateDistribution(degree);
	delete[]degree;
}





//-------------------------------------------------------------------------------




//-------------------------------------------------------------------------------------------------

#define INF INT_MAX 

List<int>* ProjectGraph::calculatePath(unsigned int** p, int i, int j) {

	int start = i;
	int end = j;

	//std::cout << start->graphData << " to " << end->graphData << std::endl;

	List<int>* path = new List<int>;
	if (p[i][j] == -1)
		return path;

	path->addNode(start);

	while (i != j) {
		i = p[i][j];
		path->addNode(i);
	}
	return path;
}

int ProjectGraph::calculateDiameter(unsigned int** distance) {
	int max = 0;
	for (int i = 0; i < vertices.getSize(); i++) {
		if (vertices.get(i) == nullptr)
			continue;
		for (int j = 0; j < vertices.getSize(); j++) {
			if (vertices.get(j) == nullptr)
				continue;
			if (distance[i][j] != INF && distance[i][j] > max)
				max = distance[i][j];
		}
	}
	return max;
}

void ProjectGraph::shortestPathDist() {

	// Declaration
	unsigned int** distance = new unsigned int* [vertices.getSize()];
	unsigned int** path = new unsigned int* [vertices.getSize()];
	for (int i = 0; i < vertices.getSize(); i++) {
		distance[i] = new unsigned int[vertices.getSize()];
		path[i] = new unsigned int[vertices.getSize()];
	}

	// Initilaize
	for (int i = 0; i < vertices.getSize(); i++) {		
		if (vertices.get(i) == nullptr)
			continue;
		for (int j = 0; j < vertices.getSize(); j++) {
			if (vertices.get(j) == nullptr)
				continue;
			if (i == j) {
				distance[i][j] = 0;
				path[i][j] = -1;
			}
			else if (vertices.get(i)->exists(j)) {
				distance[i][j] = 1;
				path[i][j] = j;
			}
			else {
				distance[i][j] = INF;
				path[i][j] = -1;
			}
		}
	}


	// Execute Floyd Algorithm
	for (int k = 0; k  < vertices.getSize(); k++) 
	{
		if (vertices.get(k) == nullptr)
			continue;
		for (int i = 0; i < vertices.getSize(); i++) 
		{
			if (vertices.get(i) == nullptr)
				continue;
			for (int j = 0; j < vertices.getSize(); j++) 
			{
				if (vertices.get(j) == nullptr)
					continue;
				if (distance[i][k] == INF || distance[k][j] == INF) 
				{
					continue;
				}
					
				if (distance[i][j] > distance[i][k] + distance[k][j])
				{
					distance[i][j] = distance[i][k] + distance[k][j];
					path[i][j] = path[i][k];
				}
			}
		}
	}
	/*
	std::cout << "Run\n";
	for (int i = 0; i < vertices.getSize(); i++) {
		for (int j = 0; j < vertices.getSize(); j++) {
			if (distance[i][j] == INF)
				std::cout <<"I ";
			else
				std::cout << distance[i][j] << " ";
		}
		std::cout << std::endl;
	}
	*/

	int diameter = calculateDiameter(distance);
	
	
	std::cout << "Shortest Paths Distribution: \n";
	for (int k = 0; k <= diameter; k++) 
	{
		bool temp = true;
		int count = 0;
		for (int i = 0; i < vertices.getSize(); i++) 
		{
			if (vertices.get(i) == nullptr)
				continue;
			for (int j = 0; j < vertices.getSize(); j++) 
			{
				if (vertices.get(j) == nullptr)
					continue;
				if (i == j)
					continue;

				List<int>* shortPath = calculatePath(path, i, j);

				if (shortPath->getSize() == k) 
				{
					if (temp) {
						if (k!=0)
						std::cout << "Hops: " << k-1 << std::endl;
						temp = false;
					}
					if (k == 0) {
						//std::cout << "No Path\n";
					}
					else {
						count++;
						for (int i = 0; i < shortPath->getSize() - 1; i++)
							std::cout << shortPath->get(i) << " -> ";
						std::cout << shortPath->get(shortPath->getSize() - 1) << std::endl;
					}
				}

				delete shortPath;
			}
		}
		if (count != 0)
		std::cout << "Total: " << count << std::endl << std::endl ;
	}
	/*
	// Calculate Paths
	std::cout << "Shortest Paths Distribution: \n";
	
	for (int i = 0; i < vertices.getSize(); i++) {
		for (int j = 0; j < vertices.getSize(); j++) {
			if (i == j)
				continue;
			
			List<GraphNode<int>*>* shortPath = calculatePath(path, i, j);


			if (shortPath->getSize() == 0)
			{
				std::cout << "No Path." << std::endl ;	
			}
			else 
			{
				for (int i = 0; i < shortPath->getSize() - 1; i++)
					std::cout << shortPath->get(i)->graphData << " -> ";
				std::cout << shortPath->get(shortPath->getSize() - 1)->graphData << std::endl;
			}
			delete shortPath;
			std::cout << std::endl;
		}
	}
	*/
	// Diameter
	
	std::cout << "Diameter : " << diameter << std::endl;

	// Cleanup
	for (int i = 0; i < vertices.getSize(); i++) {
		delete[] distance[i];
		delete[] path[i];
	}
	delete[] distance;
	delete[] path;
} 





List<int>* ProjectGraph::BFS(int s) {
	List<int>* reachable = new List<int>;
	Queue<int> q;
	q.enqueue(s);
	reachable->addNode(s);

	while (!q.isEmpty()) {
		int v;
		q.dequeue(v);

		for (int i = 0; i < vertices.get(v)->getSize(); i++)
		{
			int w = vertices.get(v)->get(i);
			if (!reachable->exists(w)) {
				q.enqueue(w);
				reachable->addNode(w);
			}
		}
	}
	return reachable;
}

List<int>* ProjectGraph::InAlgo(int s)
{
	List<int>* InArray = new List<int>;
	for (int i = 0; i < vertices.getSize(); i++)
	{	
		if (vertices.get(i) == nullptr)
			continue;

		List<int>* bfsList = BFS(i);
		if (bfsList->exists(s)) {
			InArray->addNode(i);
		}
		delete bfsList;
	}
	return InArray;
}

List<int>* ProjectGraph::OutAlgo(int s)
{
	return BFS(s);
}

List<int>* ProjectGraph::Intersection(List<int>* In, List<int>* Out)
{
	List<int>* intersect = new List<int>;

	for (int i = 0; i < In->getSize(); i++)
	{
		int v = In->get(i);
		if (Out->exists(v))
			intersect->addNode(v);
	}
	
	return intersect;
}

void ProjectGraph::printUniqueArrays(List<List<int>*>* Array, bool SCC)
{
	List<int> duplicateIndexes;

	int maxLength = 0;
	for (int i = 0; i < Array->getSize() - 1; i++) {

		if (duplicateIndexes.exists(i))
			continue;
		int value = Array->get(i)->getSize();
		if (maxLength < value)
			maxLength = value;

		for (int j = i + 1; j < Array->getSize(); j++) {

			if (duplicateIndexes.exists(j))
				break;

			List<int>* array1 = Array->get(i);
			List<int>* array2 = Array->get(j);

			if (array1->getSize() == array2->getSize()) {
				bool duplicate = true;
				for (int k = 0; k < array1->getSize(); k++) {
					if (!array2->exists(array1->get(k))) {
						duplicate = false;
						break;
					}
				}
				if (duplicate)
					duplicateIndexes.addNode(j);
			}
		}
	}

	/*
	for (int i = 0; i < Array->getSize(); i++)
	{
		List<GraphNode<int>*>* v = Array->get(i);

		for (int j = 0; j <  v->getSize(); j++)
		{
			std::cout << v->get(j)->graphData << ",";
		}
		std::cout << std::endl;
	}
	*/
	
	if (SCC)
		std::cout << "Largets SCC Size: " << maxLength << std::endl;
	else
		std::cout << "Largets WCC Size: " << maxLength << std::endl;
	for (int k = 0; k < Array->getSize(); k++) {
		if (duplicateIndexes.exists(k))
			continue;
		int value = Array->get(k)->getSize();
		if (value == maxLength)
		{
			List<int>* maxLeghtArray = Array->get(k);
			for (int i = 0; i < maxLeghtArray->getSize(); ++i)
				std::cout << maxLeghtArray->get(i)<< ",";
			std::cout << std::endl;
		}
	}


	//for (int i = 0; i < duplicateIndexes.getSize(); i++)
	//	std::cout << duplicateIndexes.get(i) << " ";
	//std::cout << std::endl;

	if (SCC)
		std::cout << "\nSize Distribution of All SCCs: " << maxLength << std::endl;
	else
		std::cout << "\nSize Distribution of All WCCs: " << maxLength << std::endl;
	for (int k = 1; k <= maxLength; ++k) {
		int count = 0;
		for (int i = 0; i < Array->getSize(); i++)
			if (!duplicateIndexes.exists(i))
				if (Array->get(i)->getSize() == k)
					count++;

		if (count == 0)
			continue;
		if (SCC)
			std::cout << "Size " << k << " : " << count << " SCC(s)\n";
		else
			std::cout << "Size " << k << " : " << count << " WCC(s)\n";
		for (int i = 0; i < Array->getSize(); i++) {
			List<int>* array = Array->get(i);
			if (!duplicateIndexes.exists(i)) {
				if (array->getSize() == k) {
					for (int i = 0; i < array->getSize(); ++i)
						std::cout << array->get(i) << ",";
					std::cout << std::endl;
				}
			}

		}
		std::cout << std::endl;

	}

}

void ProjectGraph::SCC()
{
	List<List<int>*>* sccArray = new List<List<int>*>;

	for (int i = 0; i < vertices.getSize(); i++)
	{
		if (vertices.get(i) == nullptr)
			continue;
		
		List<int>* InArray = InAlgo(i);
		List<int>* OutArray = OutAlgo(i);

		sccArray->addNode(Intersection(InArray, OutArray));

		delete InArray;
		delete OutArray;
	}

	printUniqueArrays(sccArray,true);


	for (int i = 0; i < sccArray->getSize(); ++i)
		delete sccArray->get(i);
	delete sccArray;

}

//------------------------------------------------------------------------------------------

void ProjectGraph::WCC() {
	

	List<List<int>*>* wccArray = new List<List<int>*>;

	if (directed) {
		std::cout << "Directed Graph. Returning...\n";
		return;
	}
		
	for (int i = 0; i < vertices.getSize(); i++)
	{
		if( vertices.get(i) != nullptr )
			wccArray->addNode(BFS(i));
	}

	printUniqueArrays(wccArray, false);

	for (int i = 0; i < wccArray->getSize(); ++i)
		delete wccArray->get(i);
	delete wccArray;
}
