#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define db double
#define i128 __int128
#define ui unsigned int 
#define ull unsigned long long
#define ui128 unsigned __int128

mt19937_64 rng_64(time(0));
ull X=rng_64();
ull rng(ull x){
	x^=X;
	x^=x<<13;
	x^=x>>7;
	x^=x<<17;
	x^=X;
	return x;
}

void init(int c, int t){
    return;
}

const int N=500;
int G[N+10][N+10];
pair<int,int> pos[N+10];
int P[N+10];

int d[N+10];
// const int N_2=(N+5)*(N+5);
// int n_2;
// pair<int,int> a[N_2+10];

void sol(vector<int> x){
    // cout<<"debug_sol:\n";
    // for(int i=0;i<(int)x.size();i++) cout<<x[i]<<' ';
    // cout<<'\n';

    for(int i=0;i<(int)x.size();i++)
        for(int j=0;j<(int)x.size();j++)
            if(i!=j)
                G[x[i]][x[j]]^=1;
    // invert(x);
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    for(int i=1;i<=n;i++) d[i]=0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            G[i][j]=0;
    for(int i=0;i<m;i++) G[u[i]][v[i]]=G[v[i]][u[i]]=1,d[u[i]]++,d[v[i]]++;
    
    ll ans=n*(n-1)/2;
    if((k-1)%2==0){
        int tot=0;
        for(int i=1;i<=n;i++) tot+=((d[i]&1)!=((n-1)&1));
        // cout<<"debug:"<<(((k-1)/2)%2)<<' '<<k<<' '<<tot<<"->";
        ans-=tot/2;
        if((k-1)%4==0)
            if((ans-m)&1){
                // cout<<"emmm:"<<tot<<' '<<ans-1<<'\n';
                ans-=1+(tot==0)*2;
            }
    }
    else{
        if(k%4==0) ans-=((ans-m)&1);
    }
    report(ans);

    /*part 1 n->k+2.*/
    for(int i=1;i<=n;i++) pos[i]=make_pair(((d[i]&1)!=((n-1)&1)),i);
    sort(pos+1,pos+n+1);
    reverse(pos+1,pos+n+1);//del 0 first.
    for(int i=1;i<=n;i++) P[i]=pos[i].second;

    // cout<<"debug_part_0:\n";
    // for(int i=1;i<=n;i++) cout<<P[i]<<" ";
    // cout<<'\n';
    // for(int i=1;i<=n;i++,cout<<"\n")
    //     for(int j=1;j<=n;j++)
    //         cout<<G[P[i]][P[j]]<<' ';

    // for(int x=n;x>k+2;x--){
    //     /*del i*/
    //     vector<int> now;
    //     for(int j=1;j<x;j++)
    //         if(!G[P[x]][P[j]])
    //             now.push_back(P[j]);
        
    //     // if(x==7){
    //     //     cout<<"debug:i=7\n";
    //     //     for(int j=1;j<n;j++)
    //     //         cout<<G[P[x]][P[j]]<<" ";
    //     //     cout<<"\n";
    //     // }

    //     while((int)now.size()>=k-1){
    //         vector<int> opt;
    //         opt.push_back(P[x]);
    //         for(int j=1;j<=k-1;j++){
    //             opt.push_back(now[(int)now.size()-1]);
    //             now.pop_back();
    //         }
    //         sol(opt);
    //     }
        
    //     if(!now.empty()){
    //         // cout<<"???\n";
    //         vector<int> now_2;
    //         for(int j=1;j<x;j++)
    //             if(G[P[x]][P[j]])
    //                 now_2.push_back(P[j]);
    //         int siz=(int)now.size();
    //         if(siz&1){
    //             if((k-1)%2==0){
    //                 now_2.push_back(now[(int)now.size()-1]);
    //                 now.pop_back();
    //                 siz--;
    //             }
    //             else{//(k-1) is odd.
    //                 vector<int> nxt;
    //                 nxt.clear();
    //                 nxt.push_back(P[x]);
    //                 for(int i=0;i<siz;i++) nxt.push_back(now[i]);
    //                 for(int i=0;i<(k-1)-siz;i++) nxt.push_back(now_2[i]);
    //                 sol(nxt);
    //                 now.clear(),now_2.clear();
    //                 for(int j=1;j<x;j++)
    //                     if(!G[P[x]][P[j]]) now.push_back(P[j]);
    //                     else now_2.push_back(P[j]);
    //                 siz=(int)now.size();
    //             }
    //         }
    //         vector<int> nxt;
    //         nxt.clear();
    //         nxt.push_back(P[x]);
    //         for(int i=0;i<siz/2;i++) nxt.push_back(now[i]);
    //         for(int i=0;i<(k-1)-siz/2;i++) nxt.push_back(now_2[i]);
    //         sol(nxt);
    //         nxt.clear();
    //         nxt.push_back(P[x]);
    //         for(int i=siz/2;i<siz;i++) nxt.push_back(now[i]);
    //         for(int i=0;i<(k-1)-siz/2;i++) nxt.push_back(now_2[i]);
    //         sol(nxt);
    //     }
        
    //     // if(x==7){
    //     //     cout<<"debug:i=7\n";
    //     //     for(int j=1;j<n;j++)
    //     //         cout<<G[P[x]][P[j]]<<" ";
    //     //     cout<<"\n";
    //     // }
    // }

    // n=k+2;
    // n_2=0;//12:37 how to pass n<=8????
    // for(int i=1;i<=n;i++)
    //     for(int j=i+1;j<=n;j++)
    //         a[++n_2]=make_pair(i,j);
    // for(int i=0;i<(1<<n_2);i++){
    //     int nxt=0;
    //     for(int j=0;j<(1<<n_2);j++)

    // }
    
    // cout<<"debug:\n";
    // for(int i=1;i<=n;i++) cout<<P[i]<<" ";
    // cout<<'\n';
    // for(int i=1;i<=n;i++,cout<<"\n")
    //     for(int j=1;j<=n;j++)
    //         cout<<G[P[i]][P[j]]<<' ';

    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
    
}
/*
W_B_test_ans [10:07,10:11]
g++ grader_starmap.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static -Wall -Wshadow -Wextra
./starmap
C+T [,10:52]
finally right 2h40min left.
T_construct [,11:28]
W_k%2==0 [,11:32](wait)
C_starmap_25 [,11:37]
W_part_1 n->k+2 [11:43,12:00]
C_part_1 [,12:20]
ok part 1 finished.
T_do_what [,12:28]
give up 100,W 20+80*25% [,12:40]
also give up,only 25pts [,12:42]...
well may be n<=8 is C(C(n,2),n)*poly sol,that is so bad....

0 1
8 8 3 200
1 2
2 3
3 1
3 4
4 5
5 6
6 7
7 8

0 1
7 7 4 200
1 2
2 3
3 1
3 4
4 5
5 6
6 7
*/