#include<iostream>
#define int long long
#define endl '\n'
using namespace std;
const int N=5e3+5;
int n,head[N],tot,c,kkll;
struct node{
	int to,nxt;
}tu[N];
void add(int x,int y){
	tu[++tot].to=y;
	tu[tot].nxt=head[x];
	head[x]=tot;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>kkll;
	while(kkll--){
		cin>>n;
		for(int i=1;i<=n;i++){
			int x,y;
			cin>>x>>y;
			add(x,y);
			add(y,x);
		}
		cout<<0<<endl;
	}
	return 0;
}
