// 一去那地方 那是你我共同故乡

#include<bits/stdc++.h>
#define rep(i,a,b) for(auto i=a;i<b;++i)
using namespace std;
ifstream inf("string.in");
ofstream ouf("string.out");
static constexpr auto _inf=(int)(1e9+7);
array<array<array<array<int,2>,201>,3001>,101> dis;
array<array<array<array<tuple<short,short,short,short,short>,2>,201>,3001>,101> fr;
int main(){
    ios::sync_with_stdio(false),inf.tie(nullptr);
    int c,T;inf>>c>>T;
    vector<queue<tuple<short,short,short,short>>> q;
    while(T--) [&]{
        int n,k;inf>>n>>k;
        memset(dis.data(),0x3f,sizeof(dis));
        string s;inf>>s;
        auto emplace=[&](int freec,int cnt,int pos,int ty,int w){
            while((int)(q.size())<w+1) q.emplace_back();
            q[w].emplace(freec,cnt,pos,ty);
        }; 
        vector<array<tuple<int,int,int,int>,2>> mov(n);
        rep(len,0,n){
            const auto cur_s=string(s.begin(),s.begin()+len);
            rep(c,0,2){
                const auto cur=cur_s+(char)('0'+c);
                auto pos=0,laspos=0;
                rep(i,1,len+2) if(string(s.begin(),s.begin()+i)==string(cur.end()-i,cur.end())) laspos=pos,pos=i;
                auto cntfre=0;
                rep(p,0,len+1) if(string(s.begin(),s.begin()+p)==string(cur_s.end()-p,cur_s.end())){
                    if(string(s.begin(),s.begin()+p+1)>string(cur.end()-p-1,cur.end())) ++cntfre;
                }
                auto cntpre=0;
                rep(p,1,min(len+2,n)) if(string(s.begin(),s.begin()+p)==string(cur.end()-p,cur.end())) ++cntpre;
                auto ok=(int)(pos==n);
                if(pos==n) pos=laspos;
                mov[len][c]={pos,cntfre,cntpre,ok};
            }
        }
        dis[0][0][0][0]=0;
        emplace(0,0,0,0,0);
        rep(i,0,(int)(q.size())){
            while(!q[i].empty()){
                const auto[freec,cnt,pos,ty]=q[i].front();q[i].pop();
                rep(c,0,2){
                    const auto[npos,adfc,adc,updt]=mov[pos][c];
                    const auto nfc=freec+adfc;
                    const auto nc=cnt+adc+adfc+freec;
                    if(nfc<100&&nc<k+1&&dis[nfc][nc][npos][ty|updt]>i+1){
                        dis[nfc][nc][npos][ty|updt]=i+1;
                        fr[nfc][nc][npos][ty|updt]={freec,cnt,pos,ty,c};
                        emplace(nfc,nc,npos,ty|updt,i+1);
                    }
                }
            }
        }
        auto answ=_inf,cfrc=-1,curk=k,curp=-1,curok=1;
        rep(frc,0,100) rep(p,0,n){
            if(answ>dis[frc][k][p][1]){
                answ=dis[frc][k][p][1];
                cfrc=frc;curp=p;
            }
        }
        if(answ==_inf){
            ouf<<"Impossible"<<'\n';
        }else{
            string ans;
            while(dis[cfrc][curk][curp][curok]){
                const auto[lf,lk,lp,lc,chr]=fr[cfrc][curk][curp][curok];
                ans+=(char)('0'+chr);
                cfrc=lf;
                curk=lk;
                curp=lp;
                curok=lc;
            }
            reverse(ans.begin(),ans.end());
            ouf<<ans<<'\n';
        }
    }();
    return 0;
}