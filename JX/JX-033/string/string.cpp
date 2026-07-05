#include <bits/stdc++.h>
using namespace std;

string s,vsk;
int n,k,ans=1e9;
bool pd(string t){
    int n=t.size();
    bool fl=0;
    int cnt=0;
    string v="";
    for(int i=0;i<n;i++){
        v="";
        for(int j=i;j<n;j++){
            v+=t[j];
            if(v==s)fl=1;
            if(v<s)cnt++;
        }
    }
    if(fl && cnt==k)return 1;
    return 0;
}
void dfs(int x,string t){
    if(pd(t)){
        if(ans>x)vsk=t;
        ans=min(ans,x);
        return;
    }
    if(x==16)return;
    dfs(x+1,t+"0");
    dfs(x+1,t+"1");
}
int js(int u){
    int cs=0;
    if(u!=0){
        for(int i=n-1;i>1;i--){
            while(u>(i-1)*i/2){
                u-=(i-1)*i/2;
                //cout<<1;
                cs++;
                for(int j=1;j<i;j++)cs++;
            }
        }
        while(u){
            u--;
            cs+=2;
            //cout<<10;
        }
    }
    return cs;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int tes;
    cin>>tes>>tes;
    while(tes--){
        //cout<<tes<<'\n';
        ans=1e9;
        cin>>n>>k>>s;
        bool fl=1;
        for(int i=0;i<n;i++)
            if(s[i]=='1')fl=0;
        if(fl){
            //cout<<n<<'\n';
            if(n==1){
                if(k==0){
                    cout<<0;
                    continue;
                }else {
                    cout<<"Impossible"<<'\n';
                    continue;
                }
            }
            int m=k,vs=(n+1)*n/2-1,num=0;
            //cout<<vs<<" "<<m<<'\n';
            if(vs>m){
                cout<<"Impossible"<<'\n';
                continue;
            }
            int is=0,mx=1e9,vk=0;
            int u=(k-vs)%(n-1);
            for(int i=1;i<=n;i++)cout<<0,num++;
            for(int i=1,j=(k-vs)/(n-1);i<=(k-vs)/(n-1);i++,j--){
                int ves=num+js(u+j*(n-1));
                if(mx>ves)mx=ves,is=i,vk=j*(n-1);
                //if(j==1)cout<<"is"<<ves<<'\n';
                num++;
            }
            int ves=num+js(u);
            if(mx>ves)mx=ves,is=(k-vs)/(n-1)+1,vk=0;
            num=n;
            for(int i=1;i<is;i++)cout<<0,num++;
            u+=vk;
            if(u!=0){
                for(int i=n;i>1;i--){
                    while(u>(i-1)*i/2){
                        u-=(i-1)*i/2;
                        cout<<1;
                        num++;
                        for(int j=1;j<i;j++)cout<<0,num++;
                    }
                }
                while(u){
                    u--;
                    num+=2;
                    cout<<10;
                }
            }
            //cout<<'\n'<<num<<" "<<is<<'\n';
            cout<<'\n';
            continue;
        }
        fl=1;
        for(int i=0;i<n;i++)
            if(s[i]=='0')fl=0;
        if(fl){
            int m=k,vs=(n+1)*n/2-1,num=0;
            if(vs>m){
                cout<<"Impossible\n";
                continue;
            }
            int mx=1e9,cs=0,bs=0,es=0,gs=0;
            for(int i=1;i*(i+1)/2<=k;i++){
                for(int j=n;i*(i+1)/2+(j-n+1)*(n-1)+(n-1)*n/2<=k;j++){
                    int ko=i*(i+1)/2+(j-n+1)*(n-1)+(n-1)*n/2;
                    if(ko>k)continue;
                    int g=k-ko;
                    if(g/i==0)continue;
                    if(g/i>(j+1))continue;
                    if(g/i==j+1 && g%i)continue;
                    if(g/i+g%i>j+1 && ((g-1)/(i-1)>j || (g-1)%(i-1)>j))continue;
                    //cout<<i+j<<'\n';
                    if(mx>i+j){
                        mx=min(mx,i+j),cs=j,bs=i,es=ko,gs=g;
                    }
                }
            }

            int wz=gs/bs,vst=gs/bs+gs%bs;

            if(vst>(cs+1)){
                wz=(gs-1)/(bs-1),vst=(gs-1)%(bs-1)+1;
            }
            //cout<<mx<<" "<<cs<<" "<<bs<<" "<<es<<" "<<gs<<" "<<wz<<" "<<vst<<'\n';
            for(int j=cs+1,i=1;i<=cs;i++,j--){
                if(vst==j){
                    cout<<0;
                }if(j==wz){
                    for(int k=1;k<bs;k++)cout<<0;
                }
                cout<<1;
            }
            if(vst==1){
                cout<<0;
            }if(1==wz){
                for(int k=1;k<bs;k++)cout<<0;
            }
            cout<<'\n';
            continue;
        }
        if(n<=15 && k<=200){
            dfs(1,"");
            if(ans==1e9)cout<<"Impossible"<<'\n';
            else cout<<vsk<<'\n';
        }
    }
    return 0;
}
