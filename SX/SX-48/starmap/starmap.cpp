#include "starmap.h"
void init(int c, int t){
	return;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	priority_queue<pair<int,pair<int,pair<int,int> > >,vector<pair<int,pair<int,pair<int,int> > > >,greater<pair<int,pair<int,pair<int,int> > > > >q;
	int edge[n+10][n+10];
	for(int i=0;i<n;i++)for(int j=1;j<=n;j++)edge[i][j]=0;
	for(int i=0;i<m;i++)edge[u[i]][v[i]]=edge[v[i]][u[i]]=1;
	if(k==3){
		int wer=0,num=0,mx=0;
		for(int i=0;i<n;i++){
			for(int j=i+1;j<n;j++){
				for(int t=j+1;t<n;t++){
					int res=edge[i][j]+edge[i][k]+edge[j][k];
					q.push(make_pair(res,make_pair(i,make_pair(j,k))));
					if(res<2)wer+=3-res-res,num++,mx=max(mx,res);
				}
			}
		}
		if((p-num)%2==0)report(m+wer);
		else{
			if(wer==0)report(m);
			else report(m+wer-(3-mx-mx));
		}
		int last=0,last1=0,last2=0,last3=0,cnt=0;
		std::vector<int> s;
		for(int i=1;i<=p;i++){
			int ans=q.top().first;
			int p1=q.top().second.first;
			int p2=q.top().second.second.first;
			int p3=q.top().second.second.second;
			q.pop();
			if(ans<2){
				last=ans,last1=p1,last2=p2,last3=p3;
			}
			else cnt++;
			s.clear();
			s.push_back(last1),s.push_back(last2),s.push_back(last3);
			invert(s);
		}
	}
	return;
}