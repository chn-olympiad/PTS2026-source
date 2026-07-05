#include "starmap.h"
#include <vector>

void init(int testcaseId, int countOfTestcases) {
}
void starmap(int countOfNodes, int countOfEdges, int selectionCount, int limit, std::vector<int> u, std::vector<int> v) {
		auto x = (countOfNodes - countOfEdges) / selectionCount;
		auto y = countOfEdges + selectionCount * x;
		if (y > countOfNodes) y -= selectionCount;
		report(y);
}
