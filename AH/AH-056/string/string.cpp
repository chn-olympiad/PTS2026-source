#include<bits/stdc++.h>
using namespace std;
int c,T,flag,k,n;
string a;
bool check(string s){
    int len=s.size(),cnt=0;
    for(int i=0;i<len;i++){
        for(int j=i;j<len;j++){
            if(s.substr(i,j-i+1)<a)cnt++;
        }
    }
    return (cnt==k);
}
void dfs(int x,int t,string s){
    if(x==t+1){
        if(s.find(a)!=-1&&check(s)){
            cout<<s<<endl;
            flag=1;
        }
        return ;
    }
    if(flag)return ;
    dfs(x+1,t,s+"0");
    dfs(x+1,t,s+"1");
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
        cin>>n>>k>>a;
        flag=0;
        if(c>=1&&c<=3){
            string s="";
            for(int i=n;i<=15;i++){
                dfs(1,i,s);
                if(flag)break;
            }
            if(!flag)cout<<"Impossible\n";
        }else if(c>=4&&c<=6){
            int t=(n+1)*n/2-1;
            if(t>k)cout<<"Impossible\n";
            else{
                int ans=0x3f3f3f3f,pos=0;
                for(int o=0;o<=(k-t)/(n-1);o++){
                    int cnt=0;
                    cnt+=n+o;
                    int p=k-t-o*(n-1);
                    if(p<0)break;
                    for(int i=n-1;i>=1;i--){
                        int j=p/(i*(i+1)/2);
                        cnt+=j+i*j;
                        p-=j*(i*(i+1)/2);
                        if(p==0)break;
                    }
                    if(cnt<ans){
                        ans=cnt;
                        pos=o;
                    }
                }
                for(int i=1;i<=pos+n;i++)cout<<"0";
                int p=k-t-pos*(n-1);
                for(int i=n-1;i>=1;i--){
                    int j=p/(i*(i+1)/2);
                    for(int l=1;l<=j;l++){
                        cout<<"1";
                        for(int o=1;o<=i;o++)cout<<"0";
                    }
                    p-=j*(i*(i+1)/2);
                    if(p==0)break;
                }
                cout<<endl;
            }
        }
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
