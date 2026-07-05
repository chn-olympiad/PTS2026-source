#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,f;
string s;
void dfs(int k,int l,string x){
	if(k==l){
		int sum=0,fl=1;
		string h="";
		for(int i=0;i<l;i++){
			h="";
			for(int j=1;i+j<=l;j++){
				h+=x[i+j-1];
				if(h>s){
					break;
				}
				if(h==s){
					fl=0;
					break;
				}
				sum++;
			}
		}
		if(!fl&&sum==m){
			f=0;
			cout<<x<<'\n';
		}
		return;
	}
	if(!f) return;
	dfs(k+1,l,x+'0');
	if(!f) return;
	dfs(k+1,l,x+'1');
	if(!f) return;
}
int a[3005],tot;
bool cmp(int a,int b){
	return a>b;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>t;
	if(c<=3||c>6){
		while(t--){
			cin>>n>>m>>s;
			f=1;
			for(int i=n+1;i<=15;i++){
				dfs(0,i,"");
				if(!f) break;
			}
			if(f) cout<<"Impossible\n";
		}
	}
	else if(c<=6){
		while(t--){
			cin>>n>>m>>s;
			if((n-1)*(n+2)/2>m){
				cout<<"Impossible\n";
			}
			else{
				int sum=0,count=1;
				tot=0;
				while(sum!=m){
					if(sum+count>m){
						count=1;
						tot++;
						continue;
					}
					sum+=count;
					if(count<n-1) count++;
					a[tot]++;
				}
				int f=0;
				while(!f){
					f=1;
					for(int j=0;j<tot;j++)
					for(int i=j+1;i<tot;i++){
						if(min(a[i]+1,n-1)+min(a[i]+2,n-1)==min(a[j],n-1)+min(a[tot],n-1)){
							a[j]--;
							a[tot]--;
							if(!a[tot]) tot--;
							a[i]+=2;
							f=0;
						}
					}
					sort(a,a+tot+1,cmp);
				}
				for(int i=0;i<tot;i++){
					for(int j=1;j<=a[i];j++) cout<<'0';
					cout<<'1';
				}
				for(int j=1;j<=a[tot];j++) cout<<'0';
				cout<<'\n';
			}
		}
	}
	return 0;
}
