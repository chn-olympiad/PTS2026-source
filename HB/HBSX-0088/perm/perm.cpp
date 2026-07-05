#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

const int INF = 0x3f3f3f3f, N = 3e4 + 10;
bool vis[N];

void init(int c, int t){
    return;
}

std::vector<int> perm(int n){
    vector<int> ans(n, -1);
    for(int i = 0; i <= n; i ++){
        vis[i] = 0;
    }
    priority_queue<pair<int, int> > q;
    int last = INF, pos0 = INF;
    for(int i = n - 2; i >= 0; i --){
        //[0, i]
        int now = query(0, i);
        if(now != last){
            //a new val, it is lower than all the values before
            ans[i + 1] = now;
            last = now;
            vis[now] = 1;
        }else{
            q.push( {now, i + 1} );            
        }
        if(now == 0){
            pos0 = i + 1;
            break;
        }
    }
    last = INF;
    for(int i = 1; i <= n - 1; i ++){
        //[i, n - 1]
        int now = query(i, n - 1);
        if(now != last){
            ans[i - 1] = now;
            last = now;
            vis[now] = 1;
        }else{
            // cerr << "MyCode: " << "[now, i - 1] " << now << " " << i - 1 << "\n";///
            q.push( {now, i - 1} );
        }
        if(i == pos0){
            break;
        }
    }
    for(int i = n - 1; i >= 0; i --){
        if(vis[i] == 0){
            //value i haven't been used
            int pos = q.top().second, val = q.top().first;
            q.pop();
            
            ///
            /*
            if(i <= val){
                cerr << "MyCode: Error!";
            }
            */

            ans[pos] = i;
        }
    }

    ///
    /*
    cerr << "MyCode: ";
    for(int i = 0; i < n; i ++){
        cerr << ans[i] << " ";
    }
    cerr << "\n";
    */

    return ans;
}

//int query(int l, int r);
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static