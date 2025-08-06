//19i-0600_19i-1716
//Atif Munir and Salar Ahmed
//Data structure Project
//Graphs Implementation

#include <iostream>
using namespace std;


#include "ProjectGraph.h"
#include <fstream>

void populateGraph(ProjectGraph& graph, std::string filename) {

	std::ifstream file(filename);
	std::string vertex, edge;

	int* previous = nullptr;
	
	if (!file)
		std::cout << "Error While Opening File";
	else
	{
		while (!file.eof())
		{
			getline(file, vertex, '\t');


			if (vertex[0] == '#' || vertex.empty() == true)
				continue;

			try {
				//std::cout << "Vertex 1 Read: " << vertex << std::endl;
				graph.addVertex(std::stoi(vertex));
				
			}
			catch (...) {
				std::cout << "Error Adding Vertex 1 , " << vertex << std::endl;
			}


			getline(file, edge, '\n');

			try {
				//std::cout << "Vertex 2 Read: " << edge << std::endl;
				graph.addVertex(std::stoi(edge));
				
			}
			catch (...) {
				std::cout << "Error Adding Vertex 2 , " << vertex << std::endl;
			}

			try {
				;
				graph.addEdge(std::stoi(vertex), std::stoi(edge), graph.isDirected());
				std::cout << vertex << "---" << edge << std::endl;
			}
			catch (...) {
				std::cout << "Error Adding Edge " << std::endl;
			}
		}
		file.close();
		
		graph.displayVertices();	// TODO REMOVE

		
	}
}



void displayOptions()
{
	cout << "Press 1> Run CA-AstroPh\n";
	cout << "Press 2> Run CA-GrQc\n";
	cout << "Press 3> Run com-amazon.ungraph\n";
}

int main()
{
	//Manager manager("friends.csv");

	//ProjectGraph graph(false);
	//populateGraph(graph, "Datasets/test_ap.txt");
	//graph.executeSequence();
	
	
	//graph.numberOfNodes();
	//graph.numberOfEdges();
	//graph.numberOfSourceNodes();
	//graph.numberOfSinkNodes();
	//graph.numberOfIsolatedNodes();
	//graph.numberOfBridgeEdges();
	//graph.numberOfArticulationNodes();
	//graph.shortestPathDist();

	
	//graph.FloydAlgo();
	//graph.inDegreeDist();
	//graph.outDegreeDist();
	//graph.SCC();
	//graph.WCC();
	/*
	Graph<int> g;
	g.addVertex(0);
	g.addVertex(1);
	g.addVertex(2);
	g.addVertex(3);
	g.addVertex(4);

	g.addEdge(0,1);
	g.addEdge(0,4);
	g.addEdge(1,0);
	g.addEdge(1,4);
	g.addEdge(1,2);
	g.addEdge(1,3);
	g.addEdge(2,1); 
	g.addEdge(2,3);
	g.addEdge(3,1);
	g.addEdge(3,4);
	g.addEdge(3,2);
	g.addEdge(4,3);
	g.addEdge(4,0); 
	g.addEdge(4,1);
			  
	g.displayVertices();
	*/
	//cin.get();
	//return 0;

	//std::ofstream out("out.txt");
	//std::streambuf* coutbuf = std::cout.rdbuf(); //save old buf
	//std::cout.rdbuf(out.rdbuf()); //redirect std::cout to out.txt!

	
	int choice;

	displayOptions();
	cout << "Enter Choice: ";
	cin >> choice;
	cout << endl << endl;

	
	ProjectGraph graph;
		
	switch (choice)
	{
	case 1:	
		graph.setDirected(true);
		populateGraph(graph, "Datasets/CA-AstroPh.txt");
		graph.executeSequence();
		break;

	case 2:
		graph.setDirected(true);
		populateGraph(graph, "Datasets/CA-GrQc.txt");
		graph.executeSequence();
		break;
	case 3:	
		populateGraph(graph, "Datasets/com-amazon.ungraph.txt");
		graph.executeSequence();
		break;
		

	default:
		cout << "Invalid Choice. \n";
		break;
	}
	

	cin.get();
	return 0;

}