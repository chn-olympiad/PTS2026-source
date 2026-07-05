#include<bits/stdc++.h>
using namespace std;
int c,n,m,x,y,s,t,ox,oy,r,d[100010],f=0,k,w,v[100010],bj[20][20][20];
vector<int> a[100010];
queue<int> q;
int lj(int x,int y){
	if(x==y)
		return 1;
	while(!q.empty())
		q.pop();
	for(int i=0;i<=n;++i)
		v[i]=0;
	q.push(x);
	v[x]=1;
	while(!q.empty()){
		k=q.front();
		q.pop();
		w=a[k].size();
		for(int i=0;i<w;++i)
			if(!v[a[k][i]]){
				v[a[k][i]]=v[k]+1;
				if(a[k][i]==y)
					return v[k]+1;
				q.push(a[k][i]);
			}
	}
	return 0;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;++i){
		cin>>x>>y;
		a[x].push_back(y);
		a[y].push_back(x);
		d[x]++;
		d[y]++;
	}
	for(int i=1;i<=n;++i)
		if(d[i]==n-1){
			f=i;
			break;
		}
	cin>>m;
	if(f!=0){
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)
				ox=oy=0;
			if(r==1){
				if(ox==0&&oy==0&&s!=t)
					cout<<0<<"\n";
				else if(ox==0||oy==0||s==t)
					cout<<1<<"\n";
				else if(s==f||t==f)
					cout<<2<<"\n";
				else
					cout<<3<<"\n";
				continue;
			}
			else if(r==2){
				if(ox==0){
					if(oy==0){
						if(s==f||t==f||s==t)
							cout<<1<<"\n";
						else
							cout<<0<<"\n";
					}
					else
						cout<<2<<"\n";
				}
				else{
					if(oy==0)
						cout<<2<<"\n";
					else{
						if(s==f||t==f)
							cout<<4<<"\n";
						else
							cout<<7<<"\n";
					}
				}
			}
			else{
				if(s==t)
					w=1;
				else if(s==f||t==f)
					w=2;
				else
					w=3;
				if(ox==0&&oy==0)
					cout<<1<<"\n";
				else if(ox==0||oy==0)
					cout<<w<<"\n";
				else
					cout<<w*w<<"\n";
			}
		}
	}
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		if(r==1){
			if(ox==0&&oy==0){
				if(s==t)
					cout<<1<<"\n";
				else
					cout<<0<<"\n";
			}
			else if(ox==0||oy==0)
				cout<<1<<"\n";
			else
				cout<<lj(s,t)<<"\n";
		}
		
	}
	return 0;
}
