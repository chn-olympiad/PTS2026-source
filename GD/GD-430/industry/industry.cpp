#include<bits/stdc++.h>
using namespace std;
int main(){
	srand(time(0));
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int n;cin>>n;cin>>n;
	for(int i=1,a;i<n;i++) cin>>a;
	cin>>n;
	for(int i=1;i<=n;i++) printf("%d\n",rand()%n*rand()%n);
}
