#include<bits/stdc++.h>
using namespace std;
int c,T,n,m,a[251],b[251],s[251];
vector<int>ans;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1){
			int s=0;
			for(int i=1;i<=n;i++)s^=a[i];
			if(s!=b[1])cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=1;i<n;i++)cout<<"1 ";
				cout<<"\n";
			}
			continue;
		}
		if(m==2){
			for(int i=1;i<=n;i++)s[i]=s[i-1]^a[i];
			bool ok=0;
			for(int i=1;i<=n&&!ok;i++){
				for(int j=i;j<=n&&!ok;j++){
					
					if(abs((n-j)-(i-1))%3==0)continue;
					if((j-i+1)%3==0)continue;
											
					int c1,c2,turn=0;
					c1=s[j]^s[i-1];
					c2=s[n]^c1;
					
					int l=i-1,r=n-j;
					ans.clear();
					while(!((l==1&&!r)||(!l&&r==1))){
						if(l>r){
							r+=l/2;
							for(int k=1;k<=l/2;k++)ans.push_back(1);
							l%=2;
						}
						else if(r>l){
							l+=r/2;
							for(int k=1;k<=r/2;k++)ans.push_back(2);
							r%=2;
						}
					}
					if(l==0)turn=0;
					else turn=1;
					
					if(turn==0)l=j-i+1,r=0;
					else l=0,r=j-i+1;
					while(!((l==1&&!r)||(!l&&r==1))){
						if(l>r){
							r+=l/2;
							for(int k=1;k<=l/2;k++)ans.push_back(1);
							l%=2;
						}
						else if(r>l){
							l+=r/2;
							for(int k=1;k<=r/2;k++)ans.push_back(2);
							r%=2;
						}
					}
					turn=1-l;
					if(c1==b[1]&&c2==b[2]&&!turn){
						ok=1;
						cout<<"Yes\n";
						for(int x:ans)cout<<x<<" ";
						cout<<"\n";
						break;
					}
					if(c1==b[2]&&c2==b[1]&&turn){
						ok=1;
						cout<<"Yes\n";
						for(int x:ans)cout<<x<<" ";
						cout<<"\n";
						break;
					}
				}
			}
			if(!ok)cout<<"No\n";
			continue;
		}
		cout<<"No\n";
	}
	return 0;
}
