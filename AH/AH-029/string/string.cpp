#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=1e4+5;
string s;
int c,t,n,k,i,j,w,p,x,y,r,a[N],b[N],d[N],f[N],u,v;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(4<=c&&c<=6){
		while(t--){
			cin>>n>>k>>s;
			w=n*(n-1)/2+n-1;
			if(w>k){
				cout<<"Impossible\n";
				continue;
			}
			k-=w;
			r=x=0;
			for(i=1;i<n;i++){
				x+=i;
				if(x<=k){
					a[++r]=x;
					b[r]=i+1;
				}
				else break;
			}
			a[++r]=n-1;b[r]=1;
			memset(f,0x3f,sizeof f);
			f[0]=0;
			for(i=1;i<=r;i++){
				x=a[i];y=b[i];
				for(j=x;j<=k;j++){
					if(f[j-x]+y<f[j]){
						f[j]=f[j-x]+y;
						d[j]=y;
					}
				}
			}
			vector<int> u;
			while(k){
				if(d[k]==1){
					cout<<'0';
					k-=(n-1);
				}
				else{
					u.push_back(d[k]);
					k-=a[d[k]-1];
				}
			}
			cout<<s;
			for(auto v:u){
				cout<<'1';
				for(i=1;i<v;i++)cout<<'0';
			}
			cout<<"\n";
		}
	}
	if(c<=3){while(t--){
		cin>>n>>k>>s;
		for(i=1;i<=10000;i++)f[i]=-1;
		for(i=0;i<n;i++){
			if(s[i]=='0')f[i+1]=0;else f[i+1]=1;
		}
		for(i=n;i<=15;i++){
			w=(1<<i)-1;
			for(j=0;j<=w;j++){
				for(x=1;x<=i;x++){
					a[x]=(j>>(i-x))&1;
				}
				v=0;
				for(x=1;x<=i;x++){
					u=0;
					for(y=1;y<=n;y++){
						if((a[x+y-1]<f[y]||a[x+y-1]>i))u++;
						else if(a[x+y-1]==f[y]&&y<n)u++;
						else break;
					}
					v+=u;
				}
				if(v!=k)continue;
				for(x=1;x<=i-n+1;x++){
					p=1;
					for(y=1;y<=n;y++){
						if(a[x+y-1]!=f[y]){
							p=0;break;
						}
					}
					if(p){
						for(x=1;x<=i;x++){
							cout<<a[x];
						}
						cout<<"\n";
						break;
					}
				}
				if(p)break;
			}
			if(p)break;
		}
		if(!p)cout<<"Impossible\n";
	}}
}
