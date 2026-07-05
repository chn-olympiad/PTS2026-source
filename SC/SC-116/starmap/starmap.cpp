#include "starmap.h"
#include<bits/stdc++.h>
namespace myslv{
    using namespace std;
    const int N=505;
    int cid,T,n,m,k,p;
    bitset<N>g[N];
    // set<pair<int,int>>rde;
    vector<vector<int> >ops;
    // with inside unsorted
    void fourc(int a,int b,int c,int d){
            // {
            //     cerr<<a<<" "<<b<<' '<<c<<' '<<d<<"\n";
            //     vector<int>s={a,b,c,d};sort(s.begin(),s.end());
            //     s.erase(unique(s.begin(),s.end()),s.end());
            //     assert(s.size()==4);
            //     cerr;
            // }
        vector<int>u={a,b,c,d,n+1},s;
        sort(u.begin(),u.end());
        for(int i=1,p=0;s.size()<k-2;i++){
            if(u[p]==i)p++;
            else s.push_back(i);
        }
        auto f1=[&s](int a,int b){
            s.push_back(a),s.push_back(b);
            ops.push_back(s);
            s.pop_back(),s.pop_back();
            // if(g[a][b])rde.erase({a,b}),rde.erase({b,a});
            // else rde.insert({a,b}),rde.insert({b,a});
            g[a][b]=g[b][a]=!g[a][b];
        };
        f1(a,b),f1(b,c),f1(c,d),f1(d,a);
    }//unchecked
    void pops(){
        for(vector<int>&s:ops)
            sort(s.begin(),s.end());
        sort(ops.begin(),ops.end());
        vector<vector<int> >ops2;
        for(vector<int>&s:ops){
            if(ops2.size()&&ops2.back()==s)
                ops2.pop_back();
            else ops2.push_back(s);
        }ops=ops2;
        // ops.erase(unique(ops.begin(),ops.end()),ops.end());
    }
    int main(int _n,int _m,int _k,int _p,
            std::vector<int>u,std::vector<int>v,int&remain_edge){
        // cerr<<"fgh\n";
        n=_n,m=_m,k=_k,p=_p;
        ops.clear()/*,rde.clear()*/;
        for(int i=0;i<n+5;i++)g[i]=0;
        for(int i=1;i<=n;i++)
            for(int j=1;j<=n;j++)if(i!=j)
                g[i][j]=1;
        for(int i=0;i<m;i++){
            g[u[i]][v[i]]=0;
            g[v[i]][u[i]]=0;
        }
        // cerr<<"fgh\n";
        // for(int i=1;i<=n;i++)
        //     for(int j=1;j<=n;j++)
        //         if(g[i][j])rde.insert({i,j});
        if(k==2){
            remain_edge=(n-1)*n/2;
            for(int i=1;i<=n;i++)
                for(int j=1;j<=n;j++)if(g[i][j]){
                    g[i][j]=g[j][i]=0;
                    int a=i,b=j;
                    if(a>b)swap(a,b);
                    ops.push_back({a,b});
                }
            return 0;
        }
        // {
        //     for(int i=1;i<=n;i++,cerr<<"\n")
        //         for(int j=1;j<=n;j++)
        //             cerr<<g[i][j];
        //     fourc(1,2,3,4),cerr<<"\n";
        //     for(int i=1;i<=n;i++,cerr<<"\n")
        //         for(int j=1;j<=n;j++)
        //             cerr<<g[i][j];
        //     fourc(1,2,3,4),cerr<<"\n";
        //     for(int i=1;i<=n;i++,cerr<<"\n")
        //         for(int j=1;j<=n;j++)
        //             cerr<<g[i][j];
        //     fourc(1,3,6,5),cerr<<"\n";
        //     for(int i=1;i<=n;i++,cerr<<"\n")
        //         for(int j=1;j<=n;j++)
        //             cerr<<g[i][j];
        //     fourc(1,3,6,5),cerr<<"\n";
        //     for(int i=1;i<=n;i++,cerr<<"\n")
        //         for(int j=1;j<=n;j++)
        //             cerr<<g[i][j];
        //     return 0;
        //     cerr<<"fgh\n";
        // }
        bitset<N>out;
        for(int i=1;i<=n;i++)out[i]=(g[i].count()>1);
        while(1){
            int a=-1,b,c,d;
            for(int i=1;i<=n&&a==-1;i++)if(out[i]){
                bitset<N>ls=out&g[i];
                for(int j=g[i]._Find_first();j<N;j=g[i]._Find_next(j))
                    if(i<j){
                        g[i][j]=g[j][i]=0;
                        c=g[i]._Find_first();
                        d=g[j]._Find_first();
                        if(c<N&&d<N){
                            int c2,d2;
                            if(c!=d)a=i,b=j;
                            else if((c2=g[i]._Find_next(c))<N)c=c2,a=i,b=j;
                            else if((d2=g[j]._Find_next(d))<N)d=d2,a=i,b=j;
                        }
                        g[i][j]=g[j][i]=1;
                        if(a!=-1)break;
                        // bitset<N>rs=g[i]&g[j];
                        // if(rs.count()>1||(g[i]^rs)){
                        // }
                        // // cerr<<"try: "<<i<<' '<<j<<"\n";
                        // // for(int i=1;i<=n;i++)cerr<<rs[i];
                        // // cerr<<"\n";
                        // // for(int k=1;k<=n;k++)cerr<<g[i][k];
                        // // cerr<<"\n";
                        // // for(int k=1;k<=n;k++)cerr<<g[j][k];
                        // // cerr<<"\n";
                        // rs[j]=1;
                        // if(rs==g[i])continue;
                        // rs[j]=0,rs[i]=1;
                        // if(rs==g[j])continue;
                        // a=i,b=j;break;
                    }
            }
            if(a==-1)break;
            // bitset<N>rs=g[a]&g[b],ra=g[a]^rs,rb=g[b]^rs;
            // ra[b]=0,rb[a]=0;
            // int c=ra._Find_first(),d=rb._Find_first();
            fourc(a,c,d,b);
            out[a]=(g[a].count()>1);
            out[b]=(g[b].count()>1);
            out[c]=(g[c].count()>1);
            out[d]=(g[d].count()>1);
        }
        // for(int i=1;i<=n;i++,cerr<<"\n")
        //     for(int j=1;j<=n;j++)
        //         cerr<<g[i][j];
        // cerr<<"|FGh\n";

        vector<vector<int>>tric,eg,jh2,jh3,sg;
        vector<int>vis(n+5,0);
        for(int a=1,cta;a<=n;a++)if(!vis[a]){
            if(g[a].count()==0){
                sg.push_back({a}),vis[a]++;
                continue;
            }
            if(g[a].count()==1){
                int b=g[a]._Find_first();
                if(g[b].count()==1){
                    // assert(g[a][b]&&g[b][a]),cerr;
                    eg.push_back({a,b});
                    vis[a]++,vis[b]++;
                }continue;
            }
            if(g[a].count()==2){
                int b=g[a]._Find_first(),c=g[a]._Find_next(b);
                if(g[b].count()==2&&g[c].count()==2&&g[b][c]){
                    tric.push_back({a,b,c});
                    vis[a]++,vis[b]++,vis[c]++;
                    continue;
                }
                assert(g[b].count()==1&&g[c].count()==1),cerr;
            }
            while(1){
                if(g[a].count()==0){
                    sg.push_back({a}),vis[a]++;
                    break;
                }
                if(g[a].count()==1){
                    int b=g[a]._Find_first();
                    if(g[b].count()==1){
                        assert(g[a][b]&&g[b][a]),cerr;
                        eg.push_back({a,b});
                        vis[a]++,vis[b]++;
                    }break;
                }
                if(g[a].count()==2){
                    int b=g[a]._Find_first(),c=g[a]._Find_next(b);
                    jh2.push_back({a,b,c});
                    vis[a]++,vis[b]++,vis[c]++;
                    break;
                }
                if(g[a].count()==3){
                    int b=g[a]._Find_first(),c=g[a]._Find_next(b)
                        ,d=g[a]._Find_next(c);
                    jh3.push_back({a,b,c,d});
                    vis[a]++,vis[b]++,vis[c]++,vis[d]++;
                    break;
                }
                int b=g[a]._Find_first(),c=g[a]._Find_next(b)
                    ,d=g[a]._Find_next(c),e=g[a]._Find_next(d);
                fourc(a,c,d,e),fourc(a,b,c,d);
                eg.push_back({b,c});
                eg.push_back({d,e});
                vis[b]++,vis[c]++,vis[d]++,vis[e]++;
            }
        }
        // cerr<<"tric:\n";
        // for(vector<int>s:tric)cerr<<s[0]<<' '<<s[1]<<' '<<s[2]<<'\n';
        // cerr<<"jh3:\n";
        // for(vector<int>s:jh3)
        //     cerr<<s[0]<<' '<<s[1]<<' '<<s[2]<<' '<<s[3]<<'\n';
        // cerr<<"jh2:\n";
        // for(vector<int>s:jh2)cerr<<s[0]<<' '<<s[1]<<' '<<s[2]<<'\n';
        // cerr<<"eg:\n";
        // for(vector<int>s:eg)cerr<<s[0]<<' '<<s[1]<<'\n';
        // cerr<<"sg:\n";
        // for(vector<int>s:jh2)cerr<<s[0]<<'\n';
        // for(int a=1;a<=n;a++)assert(vis[a]==1),cerr;
        // erase jh3
        while(jh3.size()>1){
            vector<int>ja,jb;
            ja=jh3.back(),jh3.pop_back();
            jb=jh3.back(),jh3.pop_back();
            fourc(ja[0],ja[1],jb[1],ja[2]);
            fourc(jb[0],jb[1],ja[2],jb[2]);
            eg.push_back({ja[1],jb[1]});
            eg.push_back({ja[2],jb[2]});
            eg.push_back({ja[0],ja[3]});
            eg.push_back({jb[0],jb[3]});
        }
        if(jh3.size()){
            vector<int>ja=jh3.back();
            jh3.pop_back();
            if(jh2.size()){
                vector<int>jb=jh2.back();
                jh2.pop_back();
                fourc(ja[0],ja[1],jb[1],ja[2]);
                fourc(jb[0],jb[1],ja[2],jb[2]);
                eg.push_back({ja[1],jb[1]});
                eg.push_back({ja[2],jb[2]});
                eg.push_back({ja[0],ja[3]});
                sg.push_back({jb[0]});
            }else if(tric.size()){
                vector<int>jb=tric.back();
                tric.pop_back();
                fourc(ja[0],ja[1],jb[1],ja[2]);
                fourc(jb[0],jb[1],ja[2],jb[2]);
                fourc(ja[1],jb[1],jb[2],ja[2]);
                eg.push_back({ja[0],ja[3]});
                sg.push_back({ja[1]});
                sg.push_back({ja[2]});
                sg.push_back({jb[0]});
                sg.push_back({jb[1]});
                sg.push_back({jb[2]});
            }else if(sg.size()){
                int a=sg.back()[0];sg.pop_back();
                fourc(a,ja[1],ja[0],ja[2]);
                jh2.push_back({a,ja[1],ja[2]});
                eg.push_back({ja[0],ja[3]});
            }
        }
        while(tric.size()>1){
            vector<int>ja,jb;
            ja=tric.back(),tric.pop_back();
            jb=tric.back(),tric.pop_back();
            fourc(ja[1],jb[1],jb[2],ja[2]);
            fourc(ja[0],ja[1],jb[1],ja[2]);
            fourc(jb[0],jb[1],ja[2],jb[2]);
            sg.push_back({ja[0]});
            sg.push_back({ja[1]});
            sg.push_back({ja[2]});
            sg.push_back({jb[0]});
            sg.push_back({jb[1]});
            sg.push_back({jb[2]});
        }
        if(tric.size()&&jh2.size()){
            vector<int>ja,jb;
            ja=tric.back(),tric.pop_back();
            jb=jh2.back(),jh2.pop_back();
            fourc(ja[1],jb[1],jb[2],ja[2]);
            fourc(ja[0],ja[1],jb[1],ja[2]);
            fourc(jb[0],jb[1],ja[2],jb[2]);
            sg.push_back({ja[0]});
            sg.push_back({ja[1]});
            sg.push_back({ja[2]});
            sg.push_back({jb[0]});
            eg.push_back({jb[1],jb[2]});
        }
        if(tric.size()&&eg.size()){
            vector<int>ja,jb;
            ja=tric.back(),tric.pop_back();
            jb=eg.back(),eg.pop_back();
            fourc(ja[1],jb[0],jb[1],ja[2]);
            fourc(jb[0],ja[1],ja[0],ja[2]);
            sg.push_back({ja[0]});
            sg.push_back({ja[1]});
            jh2.push_back({ja[2],jb[0],jb[1]});
        }
        while(jh2.size()>1){
            vector<int>ja,jb;
            ja=jh2.back(),jh2.pop_back();
            jb=jh2.back(),jh2.pop_back();
            fourc(ja[1],jb[1],jb[2],ja[2]);
            fourc(ja[0],ja[1],jb[1],ja[2]);
            fourc(jb[0],jb[1],ja[2],jb[2]);
            sg.push_back({ja[0]});
            eg.push_back({ja[1],ja[2]});
            sg.push_back({jb[0]});
            eg.push_back({jb[1],jb[2]});
        }
        if(k==3){
            if(jh3.size()){
                vector<int>ja=jh3.back();
                jh3.pop_back();
                ops.push_back({ja[0],ja[1],ja[2]});
                g[ja[0]][ja[1]]=g[ja[1]][ja[0]]=!g[ja[0]][ja[1]];
                g[ja[1]][ja[2]]=g[ja[2]][ja[1]]=!g[ja[1]][ja[2]];
                g[ja[2]][ja[0]]=g[ja[0]][ja[2]]=!g[ja[2]][ja[0]];
                eg.push_back({ja[1],ja[2]});
                eg.push_back({ja[0],ja[3]});
            }
            if(jh2.size()){
                vector<int>ja=jh2.back();
                jh2.pop_back();
                ops.push_back({ja[0],ja[1],ja[2]});
                g[ja[0]][ja[1]]=g[ja[1]][ja[0]]=!g[ja[0]][ja[1]];
                g[ja[1]][ja[2]]=g[ja[2]][ja[1]]=!g[ja[1]][ja[2]];
                g[ja[2]][ja[0]]=g[ja[0]][ja[2]]=!g[ja[2]][ja[0]];
                eg.push_back({ja[1],ja[2]});
                sg.push_back({ja[0]});
            }
            if(tric.size()){
                vector<int>ja=tric.back();
                tric.pop_back();
                ops.push_back({ja[0],ja[1],ja[2]});
                g[ja[0]][ja[1]]=g[ja[1]][ja[0]]=!g[ja[0]][ja[1]];
                g[ja[1]][ja[2]]=g[ja[2]][ja[1]]=!g[ja[1]][ja[2]];
                g[ja[2]][ja[0]]=g[ja[0]][ja[2]]=!g[ja[2]][ja[0]];
                sg.push_back({ja[0]});
                sg.push_back({ja[1]});
                sg.push_back({ja[2]});
            }
        }
        // remain_edge=n*(n-1)/2;
        // remain_edge-=eg.size();
        // remain_edge-=jh2.size()*2;
        // remain_edge-=jh3.size()*3;
        // remain_edge-=tric.size()*3;
        // cerr<<"FGh\n";
        // cerr<<"tric:\n";
        // for(vector<int>s:tric)cerr<<s[0]<<' '<<s[1]<<' '<<s[2]<<'\n';
        // cerr<<"jh3:\n";
        // for(vector<int>s:jh3)
        //     cerr<<s[0]<<' '<<s[1]<<' '<<s[2]<<' '<<s[3]<<'\n';
        // cerr<<"jh2:\n";
        // for(vector<int>s:jh2)cerr<<s[0]<<' '<<s[1]<<' '<<s[2]<<'\n';
        // cerr<<"eg:\n";
        // for(vector<int>s:eg)cerr<<s[0]<<' '<<s[1]<<'\n';
        // cerr<<"sg:\n";
        // for(vector<int>s:jh2)cerr<<s[0]<<'\n';
        // for(int i=1;i<=n;i++,cerr<<"\n")
        //     for(int j=1;j<=n;j++)
        //         cerr<<g[i][j];
        {
            remain_edge=0;
            for(int i=1;i<=n;i++)
                for(int j=i+1;j<=n;j++){
                    if(!g[i][j])remain_edge--;
                    // else cerr<<i<<' '<<j<<"\n";
                }
            // assert(chk==0),cerr;
        }return 0;
    }
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int ans=0;
    myslv::main(n,m,k,p,u,v,ans);
    report(ans),myslv::pops();
    for(std::vector<int>&s:myslv::ops)
        invert(s);
    // report(6);
    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
}