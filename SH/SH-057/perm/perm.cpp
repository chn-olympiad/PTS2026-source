#include "perm.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <functional>
#include <set>
#include <map>
#include <vector>

constexpr unsigned int UNDETERMINED = 0x3f3f3f3f;

unsigned int testcaseId;
void init(int _testcaseId, int countOfTestcases) {
		testcaseId = _testcaseId;
}

class Solver {
  public:
		unsigned int * result;
		unsigned int length;
		std::map<std::pair<unsigned int, unsigned int>, unsigned int> queryCache;
		std::set<unsigned int> undeterminedNumbers;
		Solver(unsigned int _length) {
				length = _length;
				result = (unsigned int *)malloc(sizeof(unsigned int) * (length + 1));
				memset(result, UNDETERMINED, sizeof(unsigned int) * (length + 1));
				for (unsigned int i = 0; i < length; i++) undeterminedNumbers.insert(i);
		}

		auto queryMex(unsigned int left, unsigned int right) {
				auto foundResult = queryCache.find(std::make_pair(left, right));
				if (foundResult != queryCache.end()) {
						return foundResult->second;
				}
				unsigned int result = query(left - 1, right - 1);
				queryCache.insert(std::make_pair(std::make_pair(left, right), result));
#ifdef CJJ
				printf("query(%u, %u) = %u\n", left, right, result);
#endif
				return result;
		}

		auto searchFor0() {
				unsigned int left = 1, right = length;
				while (left < right) {
						auto middle = (left + right) / 2;
						if (queryMex(left, middle)) right = middle;
						else left = middle + 1;
				}
				return left;
		}
		
		auto runAsNormalCondition() {
				auto zeroPosition = searchFor0();
				result[zeroPosition] = 0;
				undeterminedNumbers.erase(0);

				unsigned int onePosition = 0;

				if (queryMex(1, zeroPosition) > 1) {
						// 1 is in the left of 0
						unsigned int left = 1, right = zeroPosition - 1;
						while (left < right) {
								auto middle = (left + right + 1) / 2;
								if (queryMex(middle, zeroPosition) > 1) {
										left = middle;
								} else right = middle - 1;
						}
						onePosition = left;
				} else {
						// 1 is in the right of 0
						unsigned int left = zeroPosition + 1, right = length;
						while (left < right) {
								auto middle = (left + right) / 2;
								if (queryMex(zeroPosition, middle) > 1) {
										right = middle;
								} else left = middle + 1;
						}
						onePosition = left;
				}

				result[onePosition] = 1;
				undeterminedNumbers.erase(1);

				if (result[1] > 1) {
						// determine left border
						result[1] = queryMex(2, length);
						auto lastResult = result[1];
						undeterminedNumbers.erase(result[1]);
						for (unsigned int i = 3; i <= length; i++) {
								auto queryResult = queryMex(i, length);
								if (queryResult < lastResult) {
										result[i - 1] = lastResult = queryResult;
										undeterminedNumbers.erase(queryResult);
								}
								else break;
						}
				}

				auto determinedRightBorderMin = length;

				if (result[length] > 1) {
						// determine right border
						result[length] = queryMex(1, length - 1);
						auto lastResult = result[length];
						undeterminedNumbers.erase(result[length]);
						for (unsigned int i = length - 1; i > 1; i--) {
								auto queryResult = queryMex(1, i - 1);
								if (queryResult < lastResult) {
										result[i] = lastResult = queryResult;
										undeterminedNumbers.erase(queryResult);
								}
								else break;
						}
				}

				while (determinedRightBorderMin > 1 && result[determinedRightBorderMin] != UNDETERMINED) determinedRightBorderMin--;
				if (result[determinedRightBorderMin] == UNDETERMINED) determinedRightBorderMin++;

				auto cannotDeterminedRangeBorderLeft = std::min(zeroPosition, onePosition), cannotDeterminedRangeBorderRight = std::max(zeroPosition, onePosition);

				auto query01 = queryMex(cannotDeterminedRangeBorderLeft, cannotDeterminedRangeBorderRight);
				if (query01 != 2) {
						unsigned int currentIndex = cannotDeterminedRangeBorderLeft + 1;
						for (unsigned int i = *undeterminedNumbers.begin(); i < query01; i = *undeterminedNumbers.begin()) {
								while (result[currentIndex] != UNDETERMINED) currentIndex++;
								result[currentIndex] = i;
								undeterminedNumbers.erase(i);
								if (undeterminedNumbers.size() == 0) break;
						}
				}

				while (true) {
						if (undeterminedNumbers.size() == 0) break;
						auto currentSearchingNumber = *undeterminedNumbers.begin();
						if (currentSearchingNumber > result[1]) cannotDeterminedRangeBorderLeft = 1;
						if (currentSearchingNumber > result[length]) cannotDeterminedRangeBorderRight = length;
						if (currentSearchingNumber > result[determinedRightBorderMin]) {
								if (cannotDeterminedRangeBorderRight < determinedRightBorderMin) cannotDeterminedRangeBorderRight = determinedRightBorderMin;
								while (cannotDeterminedRangeBorderRight < length && currentSearchingNumber > result[cannotDeterminedRangeBorderRight]) cannotDeterminedRangeBorderRight++;
								if (currentSearchingNumber < result[cannotDeterminedRangeBorderRight]) cannotDeterminedRangeBorderRight--;
						}

						
						if (queryMex(cannotDeterminedRangeBorderLeft, cannotDeterminedRangeBorderRight) > currentSearchingNumber) {
								unsigned int currentIndex = cannotDeterminedRangeBorderLeft + 1;
								while (result[currentIndex] != UNDETERMINED) currentIndex++;
								result[currentIndex] = currentSearchingNumber;
								undeterminedNumbers.erase(currentSearchingNumber);
								break;
						} 
								if (queryMex(1, cannotDeterminedRangeBorderRight) > currentSearchingNumber) {
										// left
										unsigned int left = 1, right = cannotDeterminedRangeBorderLeft - 1;
										while (left < right) {
												auto middle = (left + right + 1) / 2;
												if (queryMex(middle, cannotDeterminedRangeBorderRight) > currentSearchingNumber) left = middle;
												else right = middle - 1;
										}
										if (result[left] != UNDETERMINED) break;
										result[left] = currentSearchingNumber;
										undeterminedNumbers.erase(currentSearchingNumber);
										cannotDeterminedRangeBorderLeft = left;
								} else {
										// right
										unsigned int left = cannotDeterminedRangeBorderRight + 1, right = length;
										while (left < right) {
												auto middle = (left + right) / 2;
												if (queryMex(cannotDeterminedRangeBorderLeft, middle) > currentSearchingNumber) right = middle;
												else left = middle + 1;
										}
										if (result[left] != UNDETERMINED) break;
										result[left] = currentSearchingNumber;
										undeterminedNumbers.erase(currentSearchingNumber);
										cannotDeterminedRangeBorderRight = left;
								
						} 
				}

				unsigned int currentIndex = 1;
				for (auto x: undeterminedNumbers) {
						while (result[currentIndex] != UNDETERMINED) currentIndex++;
						result[currentIndex] = x;
				}
		}

		auto runAsSpecialAttributeB() {
				auto zeroPosition = searchFor0();
		
				result[zeroPosition] = 0;

				unsigned int target = 1;

				unsigned int left, right;
				left = right = zeroPosition;
				
				while (left > 1 && right < length) {
						if (left > 2 && right < length - 1) {
						auto leftRemain = left, rightRemain = length - right;
						if (leftRemain >= rightRemain) {
								left -= 2;
								auto queryResult = queryMex(left, right);
								if (queryResult == target + 2) {
										result[left] = target + 1;
										result[left + 1] = target;
										target += 2;
										continue;
								} else if (queryResult == target + 1) {
										left++;
										right++;
										result[left] = target;
										result[right] = target + 1;
										target += 2;
								} else left += 2;
						} else {
								right += 2;
								auto queryResult = queryMex(left, right);
								if (queryResult == target + 2) {
										result[right] = target + 1;
										result[right - 1] = target;
										target += 2;
										continue;
								} else if (queryResult == target + 1) {
										left--;
										right--;
										result[left] = target + 1;
										result[right] =  target;
										target += 2;
								} else right -= 2;
						}
	
						}
						left--;
						if (queryMex(left, right) == target + 1) {
								result[left] = target;
								target++;
						} else {
								left++;
								right++;
								result[right] = target;
								target++;
						}
				}
				while (left > 1) result[--left] = target++;
				while (right < length) result[++right] = target++;
		}

		auto generateVector() {
				std::vector<int> vec(length);
				for (unsigned int i = 1; i <= length; i++) vec[i - 1] = result[i];
				return vec;
		}

		~Solver() {
				free(result);
		}
};

std::vector<int> perm(int length) {
		auto solver = new Solver(length);
		if (testcaseId == 11 || testcaseId == 12) solver->runAsSpecialAttributeB();
		else solver->runAsNormalCondition();
		return solver->generateVector();
}
