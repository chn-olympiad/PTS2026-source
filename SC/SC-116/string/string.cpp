#include<bits/stdc++.h>
using namespace std;
using ull=unsigned long long;
const int N=215,K=3050,MS=(1<<12)-1;
int c,T,n,k,fl[N],edv[N];
string s;
struct edge{int nx,v1,v2;}t[N][2];
struct state{int j,k,k2,t;};
bool operator==(state a,state b){
    return a.j==b.j&&a.k==b.k&&a.k2==b.k2&&a.t==b.t;
}
state nx(state u,int ch){
    #define tt t[u.j][ch]
    return {tt.nx,u.k+u.k2+tt.v1,u.k2+tt.v2,(u.t||tt.nx==n+1)};
    #undef tt
}
state dec(ull s){return{s>>25,(s>>13)&MS,(s>>1)&MS,s&1};}
ull enc(state s){return((ull)(s.j)<<25)|(s.k<<13)|(s.k2<<1)|s.t;}
using node=pair<int,ull>;
namespace f{
    const ull mod=1e7+19,PL=1.5e7+500;
    int hd[mod],pct;
    struct vv{ull a;node v;int nx;}t[PL];
    node&at(ull a){
        int u=hd[a%mod];
        for(;u;u=t[u].nx)
            if(t[u].a==a)
                return t[u].v;
        t[++pct]={a,node(),hd[a%mod]};
        hd[a%mod]=pct;
        return t[pct].v;
    }
    bool count(ull a){
        int u=hd[a%mod];
        for(;u;u=t[u].nx)
            if(t[u].a==a)return 1;
        return 0;
    }
    size_t size(){return pct;}
    void clear(){
        memset(t,0,(pct+5)*sizeof(vv));
        memset(hd,0,sizeof hd),pct=0;
    }
}
// unordered_map<ull,node>f;
// string print(ull su){
//     string ans;
//     ull ed=enc({1,0,0,0});
//     while(su!=ed){
//         ans+=(enc(nx(dec(f[su].second),1))==su?"1":"0");
//         su=f[su].second;
//     }reverse(ans.begin(),ans.end());
//     return ans;
// }
// int tct;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(cin>>c>>T;T--;){
        cin>>n>>k>>s;
        f::clear();
        // tct-=clock();
        memset(fl,0,(n+5)*sizeof(int));
        memset(edv,0,(n+5)*sizeof(int));
        memset(t,0,(n+5)*sizeof(edge));
        fl[1]=1,t[1][0].nx=t[1][1].nx=1;
        for(int i=1,ch;i<=n;i++){
            ch=s[i-1]-'0';
            fl[i+1]=t[fl[i]][ch].nx;
            t[i][ch]={i+1,0,0};
            edv[i+1]=edv[i];
            string os=s.substr(0,i);
            for(int j=1;j<=i;j++)
                if(os.substr(os.size()-j,j)<s)
                    edv[i+1]++;
            int nr=t[fl[i]][1-ch].nx;
            os=s.substr(0,i-1),os+='1'-ch;
            t[i][1-ch]={nr,0,0};
            // cerr<<"cc: "<<i<<' '<<1-ch<<' '<<nr<<"\n";
            for(int j=0;j<min(i+1-nr,(int)(os.size()));j++){
                string cs=os.substr(j,os.size()-j);
                // cerr<<j<<' '<<cs<<' '<<s<<'\n';
                if(cs<s)
                    t[i][1-ch].v2++,t[i][1-ch].v1+=cs.size();
                else{
                    int p=0;
                    while(p<s.size()&&p<cs.size()&&s[p]==cs[p])p++;
                    if(p==s.size())p--;
                    t[i][1-ch].v1+=p;
                }
            }
        }
        for(int ch=0;ch<2;ch++){
            int nr=t[fl[n+1]][1-ch].nx;
            t[n+1][1-ch]={nr,0,0};
            // cerr<<"cc: "<<n+1<<' '<<1-ch<<' '<<nr<<"\n";
            string os=s.substr(0,n);os+='1'-ch;
            for(int j=0;j<min(n+2-nr,(int)(os.size()));j++){
                string cs=os.substr(j,os.size()-j);
                // cerr<<j<<' '<<cs<<' '<<s<<'\n';
                if(cs<s)t[n+1][1-ch].v2++,t[n+1][1-ch].v1+=cs.size();
                else{
                    int p=0;
                    while(p<s.size()&&p<cs.size()&&s[p]==cs[p])p++;
                    if(p==s.size())p--;
                    t[n+1][1-ch].v1+=p;
                }
            }
        }
        // tct+=clock();
        // for(int i=0;i<=n+1;i++){
        //     cerr<<i<<' '<<fl[i]<<' '<<edv[i]<<" :{"
        //         <<t[i][0].nx<<','<<t[i][0].v1<<','<<t[i][0].v2<<"} {"
        //         <<t[i][1].nx<<','<<t[i][1].v1<<','<<t[i][0].v2<<"}\n";
        // }
        queue<ull>q;
        q.push(enc({1,0,0,0}));
        f::at(enc({1,0,0,0}))={0,-1};
        bool flg=0;string ans;
        for(;q.size();){
            ull su=q.front(),ds=f::at(su).first;
            state u=dec(su);q.pop();
            // cerr<<u.j<<' '<<u.k<<' '<<u.k2/*<<' '<<print(su)*/<<"\n";
            if(u.k+edv[u.j]==k&&u.t){
                ull ed=enc({1,0,0,0});
                while(su!=ed){
                    ans+=(enc(nx(dec(f::at(su).second),1))==su?"1":"0");
                    su=f::at(su).second;
                }reverse(ans.begin(),ans.end());
                assert(ans.size()==ds);
                flg=1;break;
            }
            for(int ch=0;ch<2;ch++){
                state v=nx(u,ch);
                if(v.k+edv[v.j]>k||v.k2>k)continue;
                ull sv=enc(v);
                // cerr<<v.j<<' '<<v.k<<' '<<v.k2<<' '
                //     <<dec(enc(v)).j<<' '<<dec(enc(v)).k
                //     <<' '<<dec(enc(v)).k2<<"\n";
                if(!f::count(sv))
                    f::at(sv)={ds+1,su},q.push(sv);
            }
        }
        // cerr<<f::size()<<"\n";
        // cerr<<f.count()<<'\n';
        if(flg)cout<<ans<<"\n";
        else cout<<"Impossible\n";
    }
    // cerr<<tct<<'\n';
    cout.flush();
    fclose(stdin);
    fclose(stdout);
    return 0;
}/*
756950
6415241
7032872
2665875
7193211
*/