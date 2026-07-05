#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
const int N=205,M=3005;
int C,T,n,k;
int w[N],v[N],dis[M],pre[M];
string s;
bool vis[M];
struct node{
	int id,d;
	node(int a,int b):id(a),d(b){}
};
bool operator <(node a,node b){
	return a.d>b.d;
}
bool f(char x[],int l,int r,int op){
	for(int i=l,j=0;i<=r&&j<s.size();i++,j++){
		if(x[i]<s[j]) return 1;
		else if(x[i]>s[j]) return 0;
	}
	if(s.size()>r-l+1) return 1;
	return 0;
}
void solve1(){
	char x[N],t[N];
	for(int l=1;l<=6;l++){
		for(int i=0;i<1<<6;i++){
			int len=0,cnt=0;
			bool flag=0;
			if(!i) t[len++]='0';
			for(int z=i;z;z>>=1) t[len++]=(z&1)+'0';
			if(len>l) break;
			for(int j=0,r=len;j<l-r;j++) t[len++]='0';
			for(int j=len-1;j>=0;j--) x[len-1-j]=t[j];
			x[len]=0;
			for(int j=0,r=0;j<len&&r<s.size();){
				if(x[j]==s[r]) j++,r++;
				else j=j-r+1,r=0;
				if(r==s.size()) flag=1;
			}
			if(!flag) continue;
			for(int j=0;j<len;j++){
				for(int r=j;r<len;r++){

					cnt+=f(x,j,r,i);
				}
			}
			if(cnt==k){
				cout<<x<<endl;
				return;
			}
		}
	}
	cout<<"Impossible"<<endl;
}
int dij(int V){
	priority_queue<node>q;
	memset(dis,0x3f,sizeof(dis));
	memset(vis,0,sizeof(vis));
	dis[0]=0;
	q.push(node(0,0));
	while(!q.empty()){
		node p=q.top();
		q.pop();
//		cout<<"u:"<<p.id<<" dis:"<<p.d<<endl;
		if(p.id==V) return p.d;
		if(vis[p.id]) continue;

		vis[p.id]=true;
		for(int i=n-1;i;i--){
			int t=p.id+v[i];
			if(dis[t]>p.d+w[i]){
				dis[t]=p.d+w[i];
				pre[t]=p.id;
				q.push(node(t,dis[t]));
			}
		}
	}
	return 1e9;
}
void h(int x,int y){
	cout<<s;
	for(int i=1;i<=x;i++) cout<<0;
	for(int i=y;i;i=pre[i]){
		cout<<1;
		for(int j=1;j<dis[i]-dis[pre[i]];j++) cout<<0;
	}
	cout<<endl;
}
void solve2(){
	int W=(n+2)*(n-1)/2;
	if(k<W){
		cout<<"Impossible"<<endl;
		return;
	}
	if(k==W){
		cout<<s<<endl;
		return;
	}
	int mn=1e9,id1,id2;
	for(int i=1;i*(n-1)<=k-W;i++){
		int res=i+dij(k-W-i*(n-1));
		if(mn>res){
			mn=res,id1=i,id2=k-W-i*(n-1);
		}
	}
	if(mn==1e9) cout<<"Impossible"<<endl;
	h(id1,id2);
}
void solve3(){
	int W=(n+2)*(n-1)/2;
	if(k<W){
		cout<<"Impossible"<<endl;
		return;
	}
	if(k==W){
		cout<<s<<endl;
		return;
	}
	int k1=k-W,x=0;
	while((2*n+x+1)*x<k1*2) x++;
	if((2*n+x+1)*x==k1*2){
		for(int i=1;i<=x;i++) cout<<0;
		cout<<s<<endl;
		return;
	}
	else{
		x--;
		k1-=(2*n+x+1)*x;
		int len=n+x,mn=2e9,id1,id2;
		for(int i=0;i<=100;i++){
			for(int j=0;j<=100;j++){
				if(i*(len-1)+(2*len+j-1)*j/2==k1){
					mn=min(mn,i+j);
					id1=i,id2=j;
				}
			}
		}
		if(mn==2e9) cout<<"Impossible"<<endl;
		else{
			for(int i=1;i<=x;i++) cout<<0;
			cout<<s;
			for(int i=1;i<=id1;i++) cout<<1;
			for(int i=1;i<=id2;i++) cout<<0;
			cout<<endl;
		}
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>k>>s;
		if(C<=3){
			solve1();
		}
		else if(4<=C&&C<=6||10<=C&&C<=20){
			for(int i=1;i<n;i++) w[i]=i+1,v[i]=(i+1)*i/2;
			solve2();
		}
		else if(7<=C&&C<=9){
			solve3();
		}
	}
	return 0;
}