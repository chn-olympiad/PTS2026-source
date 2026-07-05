#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int pos0, CC, TT;
int uper[301314];
bool visnum[301314], vispos[301314];
vector<int> asn;

void init(int c, int t)
{
    CC = c;
    return;
}

void check0pos(int l, int r)
{
    if(l == r)
    {
        pos0 = l;
        return;
    }
    int mid = (l + r) >> 1;
    if(query(l, mid) > 0) check0pos(l, mid);
    if(query(mid + 1, r) > 0) check0pos(mid + 1, r);
}

void solveA(int n)
{
    int last = 998244353, x = 0;
    for(int r = n - 2; r >= 0; r--)
    {
        x = query(0, r);
        if(x < last)
        {
            asn[r + 1] = x;
            visnum[x] = true;
            vispos[r + 1] = true;
            last = x;
        }
        else uper[r + 1] = x;
    }
    for(int i = 1; i < n-1; ++i)
    {
        if(vispos[i] == 0)
        {
            for(int j = uper[i] + 1; j < n; ++j)
            {
                if(visnum[j] == 0)
                {
                    asn[i] = j;
                    visnum[j] = true;
                    vispos[i] = true;
                    break;
                }
            }
        }
    }
}

void solveB(int n)
{
    int x = 0;
    for(int r = n - 2; r >= pos0; r--)
    {
        x = query(0, r);
        asn[r + 1] = x;
    }
    for(int l = 1; l <= pos0; ++l)
    {
        x = query(l, n - 1);
        asn[l - 1] = x;
    }
}

vector<int> perm(int n)
{
    asn.clear();
    asn.resize(n);
    memset(vispos, 0, sizeof(vispos));
    memset(visnum, 0, sizeof(visnum));

    check0pos(0, n-1);
    visnum[0] = true;
    vispos[pos0] = true;

    if(CC == 9 || CC == 10)
    {
        solveA(n);
        return asn;
    }
    if(CC == 11 || CC == 12)
    {
        solveB(n);
        return asn;
    }

    int x;
    if(0 < pos0)
    {
        cout <<"L\n";
        x = query(1, n-1);
        asn[0] = x;
        visnum[x] = true;
        vispos[0] = true;
        if(pos0 < n - 1)x = query(pos0, pos0 + 1);
        if(x == 2)
        {
            asn[pos0 + 1] = 1;
            visnum[1] = true;
            vispos[pos0 + 1] = true;
        }
        if(x == 1) uper[pos0 + 1] = 1;
    }

    if(pos0 < n - 1)
    {
        //cout <<"R\n";
        x = query(0, n-2);
        asn[n - 1] = x;
        visnum[x] = true;
        vispos[n - 1] = true;
        //cout << x <<" "<<vispos[n-1] <<visnum[x] << endl;
        if(pos0 > 0) x = query(pos0 - 1, pos0);
        if(x == 2)
        {
            asn[pos0 - 1] = 1;
            visnum[1] = true;
            vispos[pos0 - 1] = true;
        }
        if(x == 1) uper[pos0 - 1] = 1;
    }

    if( 0 < pos0 && pos0 < n - 1)
    {
        //cout <<"mid\n";
        if(vispos[pos0 - 1] == 0 && vispos[pos0 + 1] == 0) x = query(pos0 - 1, pos0 + 1);
        if(x == 3)
        {
            if(vispos[pos0 - 1] == true && vispos[pos0 + 1] == false)
            {
                vispos[pos0 + 1] == true;
                if(visnum[1] == 0) asn[pos0 + 1] = 1;
                if(visnum[2] == 0) asn[pos0 + 1] = 2;
                visnum[1] = true, visnum[2] = true;
            }
            else
            {
                vispos[pos0 - 1] == true;
                if(visnum[1] == 0) asn[pos0 - 1] = 1;
                if(visnum[2] == 0) asn[pos0 - 1] = 2;
                visnum[1] = true, visnum[2] = true;
            }
        }
    }

    int last = 998244353;
    x = 0;
    if(pos0 < n - 1)
    {
        //cout << "updR\n";
        for(int r = n - 2; r >= pos0; r--)
        {
            //cout << uper[n-1] <<endl;
            //x = query(0, r);
            //if(r == 3)
            //{
                //cout <<"R=3|4: vn: "<<visnum[1] <<" vp: "<<vispos[r+1] << endl;
                //cout <<"x: " << x <<" last: " << last << " r:" << r <<endl;
                //if(x < last && vispos[r + 1] == false && visnum[x] == false)
                            //cout <<"???????????????\n";
            //}
            if(x < last && vispos[r + 1] == false && visnum[x] == false)
            {
                //cout << "n: " <<n <<endl;
                //cout << " visnum: " << visnum[x] <<" vispos:" << vispos[r + 1]<<endl;
                //cout <<"x: " << x <<" last: " << last << " r:" << r <<endl;
                asn[r + 1] = x;
                visnum[x] = true;
                vispos[r + 1] = true;
                last = x;
                //cout << "getpos: " << r + 1 <<" num: " <<x <<endl;
            }
            else uper[r + 1] = x;
        }
    }
    if(0 < pos0)
    {
        last = 998244353;
        //cout <<"updL\n";
        for(int l = 1; l <= pos0; ++l)
        {
            x = query(l, n - 1);
            if(x < last && vispos[l - 1] == 0 && visnum[x] == false)
            {
                asn[l - 1] = x;
                visnum[x] = true;
                vispos[l - 1] = true;
                last = x;
            }
            else uper[l - 1] = x;
        }
    }

    for(int i = 1; i < n-1; ++i)
    {
        if(vispos[i] == false)
        {
            for(int j = uper[i] + 1; j < n; ++j)
            {
                if(visnum[j] == false)
                {
                    //cout << "visnum: " << visnum[j] <<" vispos:" << vispos[i]<<endl;
                    asn[i] = j;
                    visnum[j] = true;
                    vispos[i] = true;
                    //cout << "pos: " << i <<" num:" <<j<<endl;
                    break;
                }
            }
        }
    }
    //for(auto i : asn) cout << i<< " ";
        //cout <<endl;
    return asn;
}
