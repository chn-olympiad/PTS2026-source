#include<bits/stdc++.h>
using namespace std;
int c,t,pre[100];
string s;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    for(int i=1;i<=100;i++)pre[i]=i*(i+1)/2;
    while(t--){
        int n,k;
        scanf("%d%d",&n,&k);
        cin>>s;bool flag=true;
        for(int i=0;i<n;i++){
            if(s[i]=='1')flag=false;
        }
        if(flag){
            k+=(n-2)*(n-1)/2;
            int tmp=k/(n-1),res=k%(n-1),ans=1e9,atmp,ares;
            if(tmp<n){
                cout<<"Impossible\n";
                continue;
            }
            int cal=res;
            while(true){
                int sum=0,flag=1;
                while(cal){
                    int pos=upper_bound(pre+1,pre+101,cal)-pre-1;
                    cal-=pre[pos];
                    sum+=pos+1;
                    if(sum+tmp>ans)flag=0;
                }
                if(!flag)break;
                if(sum+tmp<ans)ans=sum+tmp,atmp=tmp,ares=res;
                tmp--,res+=n-1,cal=res;
            }
            string as;
            for(int i=0;i<atmp;i++)cout<<'0';
            int i=atmp;
            while(ares){
                int pos=upper_bound(pre+1,pre+101,ares)-pre-1;
                ares-=pre[pos];
                cout<<'1';
                for(int j=1;j<=pos;j++)cout<<'0';
                i+=pos+1;
            }
            cout<<"\n";
        }
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
