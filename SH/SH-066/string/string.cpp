#include<bits/stdc++.h>
using namespace std;
const int N=209;
int c,t,n,k,a[N],b[N],find_ok,ans[5009],top;
string s;
int compare1(int l1,int r1,int l2,int r2){//-1< 0= 1>
	int mn=min(r1-l1+1,r2-l2+1);
	for(int i=1;i<=mn;i++){
		int id1=l1+i-1,id2=l2+i-1;
		//cout<<"id"<<id1<<" "<<id2<<" "<<a[id1]<<" "<<b[id2]<<endl;
		if(a[id1]<b[id2]) return -1;
		else if(a[id1]>b[id2]) return 1;
	}
	if(r1-l1+1<r2-l2+1) return -1;
	else if(r1-l1+1>r2-l2+1) return 1;
	else return 0;
}
void dfs(int x,int len){
	if(find_ok==1) return;
	if(x==len+1){
		//for(int i=1;i<=len;i++) cout<<b[i];
		//cout<<endl; 
		bool flag=0;
		for(int i=1;i+n-1<=len;i++){
			int res=compare1(1,n,i,i+n-1);
			//cout<<"compare "<<i<<" "<<i+n-1<<" "<<res<<endl;
			if(res==0){
				flag=1;
				break;
			}
		}
		//cout<<"flag"<<" "<<flag<<endl;
		if(flag){
			int cnt=0;
			for(int i=1;i<=len;i++)
				for(int j=i;j<=len;j++){
					int res=compare1(1,n,i,j);
					if(res==1) cnt++;
				}
			//cout<<"cnt"<<cnt<<endl;
			if(cnt==k){
				find_ok=1;
				for(int i=1;i<=len;i++) cout<<b[i];
				cout<<endl; 
			}
		}
		return;
	}
	b[x]=0;
	dfs(x+1,len);
	b[x]=1;
	dfs(x+1,len);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	for(int tt=1;tt<=t;tt++){
		cin>>n>>k;
		cin>>s;
		for(int i=1;i<=n;i++) a[i]=s[i-1]-'0';
		if(c<=3){
			find_ok=0;
			for(int i=n;i<=15;i++) dfs(1,i);
			if(find_ok==0) cout<<"Impossible"<<endl;
		}
		else if(c<=6){
			int kk=k,x=10000;
			if((n+2)*(n-1)/2>kk) cout<<"Impossible"<<endl;
			else{
				while(x!=0&&kk!=0){
					int num;
					if(x>=n) num=(2*x-n+2)*(n-1)/2;
					else num=x*(x+1)/2;
					while(kk>=num){
						for(int i=1;i<=x;i++) cout<<"0";
						if(kk!=num) cout<<"1";
						kk-=num;
					}
					x--;
				}
				cout<<endl;
			}
		}
		else cout<<"Impossible"<<endl;
	}
	return 0;
}
