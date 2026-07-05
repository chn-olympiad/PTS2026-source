#include <stdio.h>
#include <vector>
#include <algorithm>
auto solve() {
		unsigned int stringLength, countRequirement;

		scanf("%u %u", &stringLength, &countRequirement);

		char source[stringLength + 2];
		scanf("%s", source + 1);

		std::vector<std::pair<unsigned int, unsigned int>> substrings;

		for (unsigned int i = 1; i <= stringLength; i++)
				for (unsigned int j = 1; j <= stringLength; j++)
						substrings.push_back(std::make_pair(i, j));

		std::sort(substrings.begin(), substrings.end(), [&](std::pair<unsigned int, unsigned int> a, std::pair<unsigned int, unsigned int> b) {
						auto minLength = std::min(a.second - a.first + 1, b.second - b.first + 1);
						for (unsigned int offset = 0; offset < minLength; offset++) {
								if (source[a.first + offset] != source[b.first + offset]) return source[a.first + offset] - source[b.first + offset];
						}
						if (a.second - a.first + 1 == minLength) return -1;
						return 1;
						};

						puts("Impossible");
}

auto main(void) -> int {
		freopen("string.in", "r", stdin);
		froepen("string.out", "w", stdout);

		unsigned int testcaseId, countOfTestcases;
		scanf("%u %u", &testcaseId, &countOfTestcases);

		for (unsigned int i = 1; i <= countOfTestcases; i++) solve();
		return 0;
}
