#include <stdio.h>
#include <functional>
#include <deque>
#include <queue>

auto solve() {
		unsigned int rawSequenceLength, resultSequenceLength;
		scanf("%u %u", &rawSequenceLength, &resultSequenceLength);

		unsigned int rawSequence[rawSequenceLength + 1], resultSequence[resultSequenceLength + 1];

		for (unsigned int i = 1; i <= rawSequenceLength; i++) scanf("%u", &rawSequence[i]);
		for (unsigned int i = 1; i <= resultSequenceLength; i++) scanf("%u", &resultSequence[i]);
		
		std::deque<unsigned int> sequence;
		auto operatingCounts = rawSequenceLength - resultSequenceLength;

		if (operatingCounts == 0) {
				bool accepted = true;
				for (unsigned int i = 1; i <= rawSequenceLength; i++)
						if (rawSequence[i] != resultSequence[i]) {
								accepted = false;
								break;
						}
				if (accepted) puts("Yes\n");
				else puts("No");
				return;
		}



		if (operatingCounts <= 16) {
				// testcase 1,2

				for (unsigned int operation = 0; operation < (1u << (operatingCounts)); operation++) {
#ifdef CJJ
						printf("Mock started.\n");
#endif

						sequence.clear();
						for (unsigned int i = 1; i <= rawSequenceLength; i++) sequence.push_back(rawSequence[i]);
						std::queue<unsigned int> operationRecord;
						for (unsigned int currentOperationCount = 0; currentOperationCount < operatingCounts; currentOperationCount++) {
								auto currentOperation = operation & (1u << currentOperationCount);
								if (currentOperation) {
										auto x = sequence.front();
										sequence.pop_front();
										auto y = sequence.front();
										sequence.pop_front();
										sequence.push_back(x ^ y);
#ifdef CJJ
										printf("1: remove %u, %u, add %u\n", x, y, x^y);
#endif
										operationRecord.push(1);
								} else {
										auto x = sequence.back();
										sequence.pop_back();
										auto y = sequence.back();
										sequence.pop_back();
										sequence.push_front(x ^ y);
#ifdef CJJ
										printf("2: remove %u, %u, add %u\n", x, y, x^y);
#endif
										operationRecord.push(2);
								}
						}
#ifdef CJJ
						printf("R: ");
						for (unsigned int i = 1; i <= resultSequenceLength; i++) {
								printf("%u ", sequence[i - 1]);
						}
						printf("\nT: ");
						for (unsigned int i = 1; i <= resultSequenceLength; i++) {
								printf("%u ", resultSequence[i]);
						}
						printf("\n\n");
#endif
						bool accepted = true;
						for (unsigned int position = 1; position <= resultSequenceLength; position++) {
								if (resultSequence[position] != sequence.front()) {
										accepted = false;
										break;
								}
								sequence.pop_front();
						}
						if (accepted) {
								puts("Yes");
								while (operationRecord.size()) {
										printf("%u ", operationRecord.front());
										operationRecord.pop();
								}
								puts("");
								return;
						}
				}
				puts("No");
				return;
		}
		unsigned int xorSum1 = 0, xorSum2 = 0;

		for (unsigned int i = 1; i <= rawSequenceLength; i++) xorSum1 ^= rawSequence[i];
		for (unsigned int i = 1; i <= resultSequenceLength; i++) xorSum2 ^= resultSequence[i];
		if (xorSum1 == xorSum2) {
				puts("Yes");
				for (unsigned int i = 1; i <= rawSequenceLength - resultSequenceLength; i++) {
						printf("1 ");
				}
				puts("");
		} else {
				puts("No");
		}
}

auto main(void) -> int {
		freopen("night.in", "r", stdin);
#ifndef CJJ
		freopen("night.out", "w", stdout);
#endif

		unsigned int testcaseId, countOfTestcases;
		scanf("%u %u", &testcaseId, &countOfTestcases);

		for (unsigned int i = 1; i <= countOfTestcases; i++) solve();

		return 0;
}
