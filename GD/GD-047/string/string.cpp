//记得检查空间，linux编译，多测清空
#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=210;
int c[N];
pair<int,int> f[16][1<<15][125];
struct node{int l,r;};
bool operator <(node a,node b){
	int n=min(a.r-a.l+1,b.r-b.l+1);
	for(int i=1;i<=n;i++){
		int pa=a.l+i-1,pb=b.l+i-1;
		if(c[pa]!=c[pb])return c[pa]<c[pb];
	}
	return a.r-a.l+1<b.r-b.l+1;
}
bool check(node a,node b){
	if(a.r-a.l!=b.r-b.l)return false;
	int n=min(a.r-a.l+1,b.r-b.l+1);
	for(int i=1;i<=n;i++){
		int pa=a.l+i-1,pb=b.l+i-1;
		if(c[pa]!=c[pb])return false;
	}
	return true;
	
}
node a[1145141];
void check(int n){
	int tot=0;
	for(int i=1;i<=n;i++)for(int j=i;j<=n;j++)a[++tot]={i,j};
	sort(a+1,a+tot+1);
	int w=0;
	for(int i=1;i<=n;i++)w=w*2+c[i];
	int cnt=0,k=0;
	for(int i=1;i<=tot;i++){
		if(cnt&&!check(a[i],a[i-1])){
			k+=cnt;
			cnt=0;
		}
		int len=a[i].r-a[i].l+1;
		int res=0;
		for(int j=a[i].l;j<=a[i].r;j++)res=res*2+c[j];
		if(f[len][res][k].first==0)f[len][res][k]={n,w};
		else f[len][res][k]=min(f[len][res][k],make_pair(n,w));
		cnt++;
	}
}
void dfs(int i){
	if(i-1)check(i-1);
	if(i>15)return;
	c[i]=0;
	dfs(i+1);
	c[i]=1;
	dfs(i+1);
}
void ask(){
	int n,k;char ch;
	int s=0;
	cin>>n>>k;
	for(int i=1;i<=n;i++)cin>>ch,s=s*2+ch-'0';
	
	if(k>120)return cout<<"Impossible\n",(void)0;
	auto w=f[n][s][k];
	if(w.first==0)return cout<<"Impossible\n",(void)0;
	for(int k=w.first-1;k>=0;k--)cout<<((w.second>>k)&1);
	cout<<endl;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	dfs(1);
	int cid,T;cin>>cid>>T;
	while(T--)ask();
//	for(int i=1;i<=10;i++){
//		cout<<"## "<<i<<endl;
//		int s=(1<<i)-1;
////		for(int s=0;s<(1<<i);s++){
//			for(int j=0;j<=40;j++){
//				cout<<"f: ";
//				for(int k=i-1;k>=0;k--)cout<<((s>>k)&1);
//				cout<<" "<<j<<" : ";
//				if(f[i][s][j].first==0)cout<<"-1\n";
//				else{
//					auto w=f[i][s][j];
//					for(int k=w.first-1;k>=0;k--)cout<<((w.second>>k)&1);
//					cout<<endl;
//				}
//			}
////		}
//		cout<<endl<<endl;
//	}
}

