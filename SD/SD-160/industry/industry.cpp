#include<bits/stdc++.h>
using namespace std;
int c,n,m,id[100011];
vector<int>edges[100011];
vector<pair<int,int> >a[50];
inline void dfs(int x,int fa){
	a[x].push_back({0,1});
	for(auto y:edges[x])
		if(y!=fa){
			dfs(y,x);
			for(auto z:a[y])a[x].push_back({z.first+1,z.second});
		}
	sort(a[x].begin(),a[x].end());
	vector<pair<int,int> >dd;
	for(int i=0;i<a[x].size();){
		int z=a[x][i].first,sum=0;
		while(i<a[x].size()&&a[x][i].first==z)sum+=a[x][i].second,i++;
		dd.push_back({z,sum});
	}
	a[x]=dd;
}
bool cmp(const int &A,const int &B){
//	if(a[A].size()==1&&a[B].size()==1)return 1;
	if(a[B].size()==1&&a[B][0].first==0)return 0;
	if(a[A].size()==1&&a[A][0].first==0)return 1;
	for(int i=0;i<min(a[A].size(),a[B].size());i++){
		if(a[A][i].first!=a[B][i].first)return a[A][i].first>a[B][i].first;
		if(a[A][i].second!=a[B][i].second){
//			if(a[A][i].second<a[B][i].second){
//				if(i!=a[A].size()-1)return 1;
//				return 0;
//			}
//			else{
//				if(i!=a[B].size()-1)return 0;
//				return 1;
//			}
			return a[A][i].second>a[B][i].second;
		}
	}
	return a[A].size()>a[B].size();
}
int cmp2(const vector<pair<int,int> > &A,const vector<pair<int,int> > &B){
	if(B.size()==1&&B[0].first==0&&A.size()==1&&A[0].first==0)return 2;
	if(A.size()==1&&A[0].first==0)return 1;
	if(B.size()==1&&B[0].first==0)return 0;
	for(int i=0;i<min(A.size(),B.size());i++){
		if(A[i].first!=B[i].first)return A[i].first>B[i].first;
		if(A[i].second!=B[i].second){
//			if(A[i].second<B[i].second){
//				if(i!=A.size()-1)return 1;
//				return 0;
//			}
//			else{
//				if(i!=B.size()-1)return 0;
//				return 1;
//			}
			return A[i].second>B[i].second;
		}
	}
	if(A.size()==B.size())return 2;
	return A.size()>B.size();
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++){
		int x,y;
		scanf("%d%d",&x,&y);
		edges[x].push_back(y);
		edges[y].push_back(x);
	}
	scanf("%d",&m);
	while(m--){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
//		if(5<=c&&c<=6){
			for(int i=1;i<=n;i++){
				a[i].clear();
				id[i]=i;
			}
			dfs(s,-1);
			sort(id+1,id+1+n,cmp);
			int w=0;
			for(int i=1;i<=n;i++)
				if(id[i]==t){
					w=i;
					break;
				}
			while(w>1&&cmp2(a[id[w]],a[id[w-1]])==2)w--;
			if(w<=r)printf("1\n");
			else printf("0\n");
//		}
	}
	return 0;
}
