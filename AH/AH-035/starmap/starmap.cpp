#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c,int t){return;}
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v){
	report(n*(n-1)/2);
	for(int i=1;i<=p;i++){
		srand(time(0));
		vector<int>q;
		q.clear();
		for(int i=1;i<=k;i++)q.push_back(rand()%n+1);
		invert(q);
	}
}
//我常常追忆过去(recall=recollect)
//我该在哪里停留？我问我自己
