#include <stdio.h>
#include <vector>
#include <functional>
#include <map>
#include <algorithm>

constexpr unsigned int mod = 998244353;


typedef struct _node {
		unsigned int nodeId;
		_node* parent;
		std::vector<_node*> children;
		unsigned int size, depth, chainLength;
} node;

auto quickPow(unsigned int base, unsigned int exp) {
		unsigned int result = 1;

		while (exp) {
				if (exp & 1) result = static_cast<unsigned long long>(result) * base % mod;
				base = static_cast<unsigned long long>(base) * base % mod;
				exp /= 2;
		}

		return result;
}

auto solveInverse(unsigned int x) {
		return quickPow(x, mod - 2);
}

auto solve() {
		unsigned int countOfNodes;
		scanf("%u", &countOfNodes);

		std::vector<unsigned int> edges[countOfNodes + 1];
		for (unsigned int i = 1; i < countOfNodes; i++) {
				unsigned int u, v;
				scanf("%u %u", &u, &v);
				edges[u].push_back(v);
				edges[v].push_back(u);
		}

		node nodes[countOfNodes + 1];

		for (unsigned int i = 1; i <= countOfNodes; i++)
						nodes[i].nodeId = i;

		auto root = nodes + 1;

		std::function<void(node *, node*, unsigned int)> buildTree = [&](node* current, node* parent, unsigned int depth) {
				current->size = 1;		
				current->depth = depth;
				current->parent = parent;
				current->chainLength = 1;
				for (auto node: edges[current->nodeId]) {
						if (parent == nullptr || parent->nodeId != node) {
								current->children.push_back(nodes + node);
								buildTree(nodes + node, current, depth + 1);
								current->size += nodes[node].size;
						}	
				}		
		};

		buildTree(root, nullptr, 1);

		bool isSpecialAttributeA = true;
		for (unsigned int i = 1; i <= countOfNodes; i++) {
				if (nodes[i].children.size() > 1) {
						isSpecialAttributeA = false;
						break;
				}
		}

		if (isSpecialAttributeA) {
				puts("0");
				return;
		}

		unsigned int maxDepth = 1;
		for (unsigned int i = 1; i <= countOfNodes; i++) {
				maxDepth = std::max(maxDepth, nodes[i].depth);
		}

		std::vector<_node*> nodesSortedInDepth[maxDepth + 1];
		for (unsigned int i = 1; i <= countOfNodes; i++)
				nodesSortedInDepth[nodes[i].depth].push_back(nodes + i);

		std::function<unsigned int(unsigned int, unsigned int)> calculateCurrentDepthAnswer = [&](unsigned int currentDepth, unsigned int currentPossibility) -> unsigned int {
				if (currentDepth == 0) {
						return 0u;
				}
				std::function<unsigned long long(unsigned int, unsigned int)> assignHeavyChild = [&](unsigned int currentNodeIndex, unsigned int currentPossibility) -> unsigned int {
						if (currentNodeIndex == nodesSortedInDepth[currentDepth].size()) {
								return calculateCurrentDepthAnswer(currentDepth - 1, currentPossibility);
						}
						auto currentNode = nodesSortedInDepth[currentDepth][currentNodeIndex];
						unsigned int chainLengthSum = 0;
						for (auto child: currentNode->children) chainLengthSum += child->chainLength;
						auto chainLengthSumInverse = static_cast<unsigned long long>(solveInverse(chainLengthSum));
						unsigned long long currentAnswer = 0;

						for (auto child: currentNode->children) {
								auto currentStepPossibility = chainLengthSumInverse * child->chainLength % mod;
								auto currentAllPossibility = currentStepPossibility * currentPossibility % mod;
								auto currentStepContribution = currentNode->size - 1 - child->size;
								auto currentStepAnswer = currentAllPossibility * currentStepContribution;

#ifdef CJJ
								printf("Node %u, select %u as heavy node, possibility = %llu, answers = %llu, edgesContribution = %u\n", currentNode->nodeId, child->nodeId, currentAllPossibility, currentStepAnswer, currentStepContribution);
#endif

								currentNode->chainLength = child->chainLength + 1;
								currentAnswer += assignHeavyChild(currentNodeIndex + 1, currentAllPossibility);
								currentAnswer += currentStepAnswer;
								currentAnswer %= mod;
												}

						if (currentNode->children.size() == 0) {
								return assignHeavyChild(currentNodeIndex + 1, currentPossibility);
						}

						return currentAnswer;
				};
				return assignHeavyChild(0, currentPossibility);
		};

		auto ans = calculateCurrentDepthAnswer(maxDepth, 1);
		printf("%u\n", ans);
}

auto main(void) -> int {
		freopen("recollector.in", "r", stdin);
#ifndef CJJ
		freopen("recollector.out", "w", stdout);
#endif

		unsigned int testcaseId, countOfTestcases;
		scanf("%u %u", &testcaseId, &countOfTestcases);

		for (unsigned int cjj = 1; cjj <= countOfTestcases; cjj++) {
				solve();
		}
		return 0;
}
