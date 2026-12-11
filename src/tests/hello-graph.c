#include "Porong/graph.h"

int main(){
	Graph*graph= mkgraph();

	graph= add_data_to_graph(graph, "Pororo");
	graph= add_data_to_graph(graph, "Petty");
	graph= add_data_to_graph(graph, "Harry");
	graph= add_data_to_graph(graph, "Linux");
	graph= add_data_to_graph(graph, "Penguin");
	graph= add_data_to_graph(graph, "Tux");
	graph= add_data_to_graph(graph, "Ubuntu");
	graph= add_data_to_graph(graph, "Debian");

	graph= connect_n2n(graph, "Pororo", "Petty");
	graph= connect_n2n(graph, "Petty", "Pororo");

	printgraph(graph);

	rmgraph(graph);
	return 0;
}
