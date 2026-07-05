# include <bits/stdc++.h>
using namespace std;
const int N=6000;
int c,t,n;

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin >>c>>t;
	while(t--){
		int x,y;bool l=true;
		cin >>n;
		for (int i=1;i<n;i++){
			cin >>x>>y;
			if (x+1!=y)	l=false;
		}
		if (l==true){
			cout <<0<<endl;
			continue;
		}
	}
	return 0;
}
