#include <bits/stdc++.h>
using namespace std;
int cnt,c,T,n,k;
string s;
void finala(int x){
    char ans1[3010],ans2[3010];
    memset(ans1,0,sizeof(ans1));
    memset(ans2,0,sizeof(ans2));
    int top1=0,top2=0;
    int k1=x-n+1,k2=x;
    ans1[++top1]='0';
    while(k1){
        ans1[++top1]='1';
        int num=0,sum=0;
        while(sum<k1) ++num,sum+=num;
        if(sum>k1) sum-=num,--num;
        for(int i=1;i<=num;i++)
            ans1[++top1]='0';
        k1-=sum;
    }
    while(k2){
        ans2[++top2]='1';
        int num=0,sum=0;
        while(sum<k2) ++num,sum+=num;
        if(sum>k2) sum-=num,--num;
        for(int i=1;i<=num;i++)
            ans2[++top2]='0';
        k2-=sum;
    }
    if(top2>top1)
        for(int i=1;i<=top1;i++)
            cout<<ans1[i];
    else
        for(int i=1;i<=top2;i++)
            cout<<ans2[i];
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    for(int t=1;t<=T;t++){
        cnt=0;
        cin>>n>>k;
        cin>>s;
        k-=(n+2)*(n-1)/2;
        if(k<0) cout<<"Impossible\n";
        else{
            cout<<s;
            if(!k) cout<<"\n";
            else{
                int num=k/(n-1),sum=0;
                k=k%(n-1);
                for(int i=1;i<num;i++)
                    cout<<'0';
                finala(k+n-1);
                cout<<"\n";
            }
        }
    }
    return 0;
}
