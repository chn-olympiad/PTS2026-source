#include<bits/stdc++.h>
using namespace std;
int p[1005];
int main(){
	srand(time(0));
	freopen("qwq.in","w",stdout);
	cout<<"15 1\n";
	cout<<"1000\n";
	for(int i=1;i<=1000;++i)p[i]=i;
	random_shuffle(p+1,p+1001);
	for(int i=1;i<=1000;++i)cout<<p[i]-1<<" ";
	return 0;
}
