#include<bits/stdc++.h>
using namespace std;
inline int _(){
	int f=1,x=0;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-f;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return f*x;
}
inline void __(int x,int opt){
	char ch[185];
	int top=0;
	if(x<0)putchar('-'),x=-x;
	do{
		ch[++top]=x%10+'0';
		x/=10;
	}while(x);
	for(int i=top;i>=1;i--)putchar(ch[i]);
	if(opt==1)putchar(' ');
	if(opt==2)putchar('\n');
}
int c,t;
int n,m;
int a[255],b[255],d[255];
void _8pts(){
	for(int i=0;i<(1<<(n-m));i++){
		deque<int>q;while(!q.empty())q.pop_front();
		for(int j=1;j<=n;j++)q.push_back(a[j]);
		for(int j=0;j<n-m;j++){
			if(i&(1<<j)){
				int x=q.back();q.pop_back();
				int y=q.back();q.pop_back();
				q.push_front(x^y);
			}
			else{
				int x=q.front();q.pop_front();
				int y=q.front();q.pop_front();
				q.push_back(x^y);
			}
		}
		for(int j=1;j<=m;j++)d[j]=q.front(),q.pop_front();
		bool flg=1;
		for(int j=1;j<=m;j++)flg&=(d[j]==b[j]);
		if(flg){
			printf("Yes\n");
			for(int j=0;j<n-m;j++){
				if(i&(1<<j))__(2,1);
				else __(1,1);
			}
			putchar('\n');
			return;
		}
	}
	printf("No\n");
}
void _4pts(){
	int shu=0;
	for(int i=1;i<=n;i++)shu^=a[i];
	if(shu==b[1]){
		printf("Yes\n");
		for(int j=1;j<=n-m;j++)__(1,1);
		putchar('\n');
	}
	else printf("No\n");
}
int pre[255];
bool check(int l,int r,int opt){
	deque<int>q;while(!q.front())q.pop_front();
	for(int i=1;i<=n;i++){
		if(l<=i&&i<=r)q.push_back(opt);
		else q.push_back(3-opt);
	}
	vector<int>optt;optt.clear();
	while(q.size()>2){
		int x,y;
		x=q.front();q.pop_front();y=q.front();q.pop_front();
		if(x==y){
			q.push_back(x);
			optt.push_back(1);
			continue;
		}
		else q.push_front(y),q.push_front(x);
		x=q.back();q.pop_back();y=q.back();q.pop_back();
		if(x==y){
			q.push_front(x);
			optt.push_back(2);
			continue;
		}
		else q.push_back(y),q.push_back(x);
		return 0;
	}
	if(q.front()==2)return 0;
	printf("Yes\n");
	for(auto to:optt)__(to,1);
	printf("\n");
	return 1;
}
void _12pts(){
	for(int l=1;l<=n;l++){
		for(int r=l;r<=n;r++){
			if((pre[r]^pre[l-1])==b[1]&&(pre[l-1]^pre[n]^pre[r])==b[2]){
				if(check(l,r,1))return;
			}
			if((pre[r]^pre[l-1])==b[1]&&(pre[l-1]^pre[n]^pre[r])==b[2]){
				if(check(l,r,2))return;
			}
		}
	}
	printf("No\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=_();t=_();
	while(t--){
		n=_();m=_();
		for(int i=1;i<=n;i++)a[i]=_(),pre[i]=pre[i-1]^a[i];
		for(int i=1;i<=m;i++)b[i]=_();
		if(c<=2)_8pts();
		else if(c==3)_4pts();
		else if(4<=c&&c<=6)_12pts();
		for(int i=1;i<=n;i++)pre[i]=0;
	}
}

