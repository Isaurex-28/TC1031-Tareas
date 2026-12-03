#ifndef Graph_H_
#define Graph_H_

#include <string>
#include <stdio.h>
#include <sstream>
#include <fstream>
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <list>
#include <algorithm>
#include <new>

using namespace std;


class Graph {
private:
		int edgesList;
		int edgesMat;
		int nodes;
    vector<int> *adjList;
		int *adjMatrix;
		//vector<Type> *vect = new vector<Type>

public:
		Graph(int);
		Graph();
		int addEdgeAdjList(int, int);
		int addEdgeAdjMatrix(int, int);
		string printAdjList();
		string printAdjMat();
		string printAdjMat_clean();
		string DFS(int, int);
		string depthHelper(int, int, stack<int>&, list<int>&, vector<vector<int>>&);
		string BFS(int, int);
		string breadthHelper(int, int, queue<int>&, list<int>&, vector<vector<int>>&);
		string print_visited(list<int>);
		string print_path(vector<vector<int>>&,int ,int);
		bool contains(list<int>, int);
		void sortAdjList();
		int readEdges(string, vector<int>&);
		int loadGraphList(string, int);
		int loadGraphMat(string, int, int);
};


// reads edges written like "(0,1) (0,4)" and stores them in pairs
int Graph::readEdges(string input, vector<int> &edges){
	int i = 0;
	int n = input.size();
	int vals[2];
	while (i < n){
		if (input[i] == ' '){
			i++;
		} else if (input[i] == '('){
			i++;
			vals[0] = vals[1] = 0;
			for (int k = 0; k < 2; k++){
				if (i >= n || !isdigit(input[i])){
					return -1;
				}
				while (i < n && isdigit(input[i])){
					vals[k] = vals[k]*10 + (input[i] - '0');
					i++;
				}
				if (k == 0){
					if (i >= n || input[i] != ','){
						return -1;
					}
					i++;
				}
			}
			if (i >= n || input[i] != ')'){
				return -1;
			}
			i++;
			edges.push_back(vals[0]);
			edges.push_back(vals[1]);
		} else {
			return -1;
		}
	}
	return 0;
}

int Graph::loadGraphList(string input, int a){
	vector<int> edges;
	if (a <= 0 || readEdges(input, edges) == -1){
		return -1;
	}
	adjList = new (nothrow) vector<int>[a];
	if (adjList == nullptr){
		return -1;
	}
	nodes = a;
	for (int i = 0; i + 1 < edges.size(); i += 2){
		if (addEdgeAdjList(edges[i], edges[i+1]) == -1){
			return -1;
		}
	}
	sortAdjList();
	return 0;
}

int Graph::loadGraphMat(string input, int a, int b){
	vector<int> edges;
	if (a <= 0 || b <= 0 || readEdges(input, edges) == -1){
		return -1;
	}
	adjMatrix = new (nothrow) int [a*b];
	if (adjMatrix == nullptr){
		return -1;
	}
	nodes = a;
	for (int i = 0; i < a*b; i++)
		adjMatrix[i] = 0;
	for (int i = 0; i + 1 < edges.size(); i += 2){
		if (addEdgeAdjMatrix(edges[i], edges[i+1]) == -1){
			return -1;
		}
	}
	return 0;
}

Graph::Graph() {
	edgesList = edgesMat = 0;
	nodes = 0;
	adjList = nullptr;
	adjMatrix = nullptr;
}

Graph::Graph(int n) {
	nodes = n;
	adjList = new (nothrow) vector<int>[nodes];
	adjMatrix = new (nothrow) int [nodes*nodes];
	if (adjList == nullptr || adjMatrix == nullptr){
		nodes = 0;
	} else {
		for (int i = 0; i < nodes*nodes; i++)
			adjMatrix[i] = 0;
	}
	edgesList = edgesMat = 0;
}

int Graph::addEdgeAdjList(int u, int v){
	if (adjList == nullptr || u < 0 || v < 0 || u >= nodes || v >= nodes){
		return -1;
	}
	adjList[u].push_back(v);
	adjList[v].push_back(u);
	edgesList++;
	return 0;
}

int Graph::addEdgeAdjMatrix(int u, int v){
	if (adjMatrix == nullptr || u < 0 || v < 0 || u >= nodes || v >= nodes){
		return -1;
	}
	adjMatrix[u*nodes+v] = 1;
	adjMatrix[v*nodes+u] = 1;
	edgesMat++;
	return 0;
}

string Graph::printAdjList(){
	  stringstream aux;
		if (adjList == nullptr){
			return "-1";
		}
		for (int i = 0; i < nodes; i++){
	        aux << "vertex "
	             << i << " :";
	        for (int j = 0; j < adjList[i].size(); j ++){
							 aux << " " << adjList[i][j];
					}
	        aux << " ";
    }
		return aux.str();

}

void Graph::sortAdjList(){
	if (adjList == nullptr){
		return;
	}
	for (int i = 0; i < nodes; i++)
		sort(adjList[i].begin(),adjList[i].end());
}

string Graph::printAdjMat(){
	stringstream aux;
	if (adjMatrix == nullptr){
		return "-1";
	}
	for (int i = 0; i < nodes; i++){
	   for (int j = 0; j < nodes; j++){
			 aux << adjMatrix[i*nodes+j] << " ";
		 }
  }
	return aux.str();
}

string Graph::printAdjMat_clean(){
	stringstream aux;
	if (adjMatrix == nullptr){
		return "-1";
	}
	aux << "\n nodes \t";
	for (int i = 0; i < nodes; i++){
			aux << "\t" << i ;
	}
	aux << "\n";
	for (int i = 0; i < nodes; i++){
		 aux << i << "\t";
	   for (int j = 0; j < nodes; j++){
			 aux << "\t" << adjMatrix[i*nodes+j];
		 }
	   aux << "\n";
  }
	return aux.str();
}

string Graph::DFS(int start, int goal){
	if (adjList == nullptr || start < 0 || goal < 0 || start >= nodes || goal >= nodes){
		return "-1";
	}
	stack<int> st;
	list<int> visited;
	vector<vector<int>> paths(nodes, vector<int>(1, -1));
	string ans;

	st.push(start);
	ans = depthHelper(start, goal, st, visited, paths);
	if (contains(visited, goal) && start != goal){
		ans += print_path(paths, start, goal);
	}
	return ans;
}

string Graph::depthHelper(int current,
	int goal,
	stack<int> &st,
	list<int> &visited,
	vector<vector<int>> &paths){

	if (st.empty()){
		return " node not found";
	}
	current = st.top();
	st.pop();

	if (contains(visited, current)){
		return depthHelper(current, goal, st, visited, paths);
	}
	visited.push_back(current);

	if (current == goal){
		return print_visited(visited);
	}

	for (int i = adjList[current].size() - 1; i >= 0; i--){
		int v = adjList[current][i];
		if (!contains(visited, v)){
			st.push(v);
			paths[v][0] = current;
		}
	}
	return depthHelper(current, goal, st, visited, paths);
}

string Graph::BFS(int start, int goal){
	if (adjList == nullptr || start < 0 || goal < 0 || start >= nodes || goal >= nodes){
		return "-1";
	}
	list<int> visited;
	queue<int> qu;
	int current;
	vector<vector<int>> paths(nodes, vector<int>(1, -1));
	string ans;

	qu.push(start);
	ans = breadthHelper(start, goal, qu, visited, paths);
	if (contains(visited, goal) && start != goal){
		ans += print_path(paths, start, goal);
	}
	return ans;
}

string Graph::breadthHelper(int current,
	int goal,
	queue<int> &qu,
	list<int> &visited,
	vector<vector<int>> &paths){

	if (qu.empty()){
		return " node not found";
	}
	current = qu.front();
	qu.pop();

	if (contains(visited, current)){
		return breadthHelper(current, goal, qu, visited, paths);
	}
	visited.push_back(current);

	if (current == goal){
		return print_visited(visited);
	}
	for (int i = 0; i < adjList[current].size(); i++){
		int v = adjList[current][i];
		if (!contains(visited, v)){
			qu.push(v);
			if (paths[v][0] == -1){
				paths[v][0] = current;
			}
		}
	}
	return breadthHelper(current, goal, qu, visited, paths);
}


bool Graph::contains(list<int> ls, int node){
		list<int>::iterator it;
		it = find(ls.begin(), ls.end(), node);
		if(it != ls.end())
			return true;
		else
			return false;
}

string Graph::print_visited(list<int> q){
	stringstream aux;
	aux << "visited: ";
	while (!q.empty()){
    aux << q.front() << " ";
    q.pop_front();
  }
	return aux.str();
}

string Graph::print_path(vector<vector <int>> &path, int start, int goal){
	int node =  path[goal][0];
	stack<int> reverse;
	reverse.push(goal);
	stringstream aux;
	aux  << "path:";
	while (node != start) {
		reverse.push(node);
    node = path[node][0];
  }
	reverse.push(start);
	while (!reverse.empty()) {
		aux << " " << reverse.top() ;
		reverse.pop();
  }
	return aux.str();
}
#endif /* Graph_H_ */
