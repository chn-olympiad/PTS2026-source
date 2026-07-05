#include<bits/stdc++.h>
using namespace std;
int pro[200005],nex[200005],head[200005],cnt=-1,f[100005],ans[100005],l=0;
int cunfa[100005];
vector <int>a[100005];
struct node{
	vector<int> x;
	int id;
}cun[100005];
void ll(int x,int y){
	pro[++cnt]=y;
	nex[cnt]=head[x];
	head[x]=cnt;
}
void dfs(int x,int fa){
	cunfa[x]=fa;
	for(int i=head[x];i!=-1;i=nex[i]){
		int y=pro[i];
		if(y==fa){
			continue;
		}
		dfs(y,x);
		int len=a[y].size()+1;
		a[x].push_back(len);
	}
}
bool cmp(int x,int y){
	return x>y;
}
bool cmp1(node v1,node v2){
	vector<int> x,y;
	x=v1.x;
	y=v2.x;
	queue<int> q1,q2;
	for(auto i:x){
		q1.push(i);
	} 
	for(auto i:y){
		q2.push(i);
	}
	while(!q1.empty()&&!q2.empty()){
		int t1=q1.front();
		q1.pop();
		int t2=q2.front();
		q2.pop();
		if(t1>t2){
			return 1;
		}
		else if(t1<t2){
			return 0;
		}
	}
	if(!q1.empty()){
		return 1;
	}
	return 0;
}
bool pan(node v1,node v2){
	vector<int> x,y;
	x=v1.x;
	y=v2.x;
	if(x.size()!=y.size()){
		return 0;
	}
	queue<int> q1,q2;
	for(auto i:x){
		q1.push(i);
	} 
	for(auto i:y){
		q2.push(i);
	}
	while(!q1.empty()&&!q2.empty()){
		int t1=q1.front();
		q1.pop();
		int t2=q2.front();
		q2.pop();
		if(t1!=t2){
			return 0;
		}
	}
	return 1;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	memset(head,-1,sizeof(head));
	int c,n;
	scanf("%d %d",&c,&n);
	for(int i=1;i<n;i++){
		int x,y;
		scanf("%d %d",&x,&y);
		ll(x,y);
		ll(y,x);
	}
	int m;
	scanf("%d",&m);
	while(m--){
		int s,t,ox,oy,r;
		scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
		for(int i=1;i<=n;i++){
			a[i].clear();
		}
		dfs(s,0);
		for(int i=1;i<=n;i++){
			sort(a[i].begin(),a[i].end(),cmp);
		}
		for(int i=1;i<=n;i++){
			cun[i].x=a[i];
			cun[i].id=i;
		}
		sort(cun+1,cun+1+n,cmp1);
		for(int i=1;i<=n;i++){
			if(pan(cun[i],cun[i-1])){
				f[cun[i].id]=f[cun[i-1].id];
			}
			else{
				f[cun[i].id]=i;
			}
		}
//		for(int i=1;i<=n;i++){
//			printf("%d ",f[i]);
//		}
//		printf("\n");
		if(ox==0&&oy==0){
			if(f[t]<=r){
				printf("1\n");
			}
			else{
				printf("0\n");
			}
		}
		else{
			l=0;
			for(int i=t;i!=0;i=cunfa[i]){
				ans[++l]=i;
			}
			if(ox==0){
				int shu=0;
				for(int i=1;i<=l;i++){
					if(f[i]<=r){
						shu++;
					}
				}
				printf("%d\n",shu);
			}
			else if(oy==0){
				if(r==1){
					if(f[t]==1){
						printf("1\n");
					}
					else{
						printf("0\n");
					}
				}
				else{
					printf("%d\n",r);
				}
			}
			else{
				printf("%d\n",r);
			}
		}
	}
	return 0;
}
