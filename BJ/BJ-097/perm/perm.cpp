#include "perm.h"
#include<vector>
#include<iostream>
#include <bits/stdc++.h>
using namespace std;

int cc, tt, ttmp, tttmp, lastt1, lastt2, nowk, loc, lbound, rbound, mid, meml[30010], memk[30010], memlen;
int loca[30010], loclen;
int jjum[30010];
int chosss[30010], chosslen;
bool vis[30005], flag;
void init(int c, int t) {
    cc = c;
    tt = t;
}

//0 1 6 4 8 7 3 2 5 9
// 6 3 2 8 1 7 5 0 9 4
// 8 2 9 5 1 0 3 4 7 6

std::vector<int> perm(int n) {
    lastt1 = 0;
    lastt2 = 0;
    nowk = 0;
    chosslen = 0;
    loclen = 0;
    for (int i = 0;i < n;i++)
        vis[i] = false;

    memlen = 0;
    for (int i = 0;i < n + 3;i++) {
        meml[i] = 0;
        memk[i] = 0;
    }

    vector<int> pc(n);
    for (int i = 0;i < n;i++)
        pc[i] = -1;
    lbound = 0;
    rbound = n - 1;
    while (lbound < rbound) {
        mid = (lbound + rbound) >> 1;
        ttmp = query(0, mid);
        if (ttmp >= 1) {
            rbound = mid;
        }
        else {
            lbound = mid + 1;
        }
    }

    pc[lbound] = 0;
    vis[0] = true;
    lastt1 = lbound;
    meml[0] = lastt1;
    //cout << lastt1;
    /*for (int i = 0;i < n;i++) {
        ttmp = query(i, i);
        if (ttmp == 1) {
            pc[i] = 0;
            vis[0] = true;
            lastt1 = i;
            break;
        }
    }*/
    flag = false;
    if (0 <= lastt1 - 1) {
        lbound = 0;
        rbound = lastt1 - 1;
        while (lbound < rbound) {
            mid = (lbound + rbound + 1) >> 1;
            ttmp = query(mid, lastt1);
            if (ttmp >= 2)
                lbound = mid;
            else
                rbound = mid - 1;
        }

        ttmp = query(lbound, lastt1);
        if (ttmp >= 2) {
            pc[lbound] = 1;
            vis[1] = true;
            lastt2 = lbound;
            meml[1] = lastt2;
            memk[1] = ttmp - 1;
            flag = true;
        }
    }

    /*for (int j = lastt1 - 1;j >= 0;j--) {
        ttmp = query(j, lastt1);
        if (ttmp >= 2) {
            pc[j] = 1;
            vis[1] = true;
            lastt2 = j;
            flag = true;
            break;
        }
    }*/

    if (!flag) {
        lbound = lastt1 + 1;
        rbound = n - 1;
        while (lbound < rbound) {
            mid = (lbound + rbound) >> 1;
            ttmp = query(lastt1, mid);
            if (ttmp >= 2)
                rbound = mid;
            else
                lbound = mid + 1;
        }
        pc[lbound] = 1;
        vis[1] = true;
        lastt2 = lbound;
        meml[1] = lastt2;
        /*for (int j = lastt1 + 1;j < n;j++) {
            ttmp = query(lastt1, j);
            if (ttmp >= 2) {
                pc[j] = 1;
                vis[1] = true;
                lastt2 = j;
                break;
            }
        }*/
        ttmp = query(lastt1, lbound);
        memk[1] = ttmp - 1;
    }

    if (lastt1 > lastt2) {
        tttmp = lastt1;
        lastt1 = lastt2;
        lastt2 = tttmp;
    }

    memlen = 2;

    while (nowk < n) {
        nowk = ttmp;
        if (nowk == n) {
            break;
        }



        /*loc = lastt1 + 1;
        for (int i = lastt1 + 1;loc < lastt2 && min(pc[lastt1], pc[lastt2]) + i - lastt1 < nowk;i++) {
            if (vis[min(pc[lastt1], pc[lastt2]) + i - lastt1])
                continue;
            for (;pc[loc] != -1;loc++);
            if (loc >= lastt2)
                break;
            pc[loc] = min(pc[lastt1], pc[lastt2]) + i - lastt1;
            vis[pc[loc]] = true;
        }*/




        //for (int i = 0;i < n;i++)
            //cout << pc[i] << ' ';
        //cout << endl << endl;

        flag = false;
        if (0 <= lastt1 - 1) {
            lbound = 0;
            rbound = lastt1 - 1;
            while (lbound < rbound) {
                mid = (lbound + rbound + 1) >> 1;
                ttmp = query(mid, lastt2);
                if (ttmp >= nowk + 1)
                    lbound = mid;
                else
                    rbound = mid - 1;
            }

            ttmp = query(lbound, lastt2);
            if (ttmp >= nowk + 1) {
                pc[lbound] = nowk;
                vis[nowk] = true;
                lastt1 = lbound;
                meml[memlen++] = lastt1;
                flag = true;
                memk[memlen - 1] = ttmp - 1;
            }
        }

        /*
        for (int j = lastt1 - 1;j >= 0;j--) {
            ttmp = query(j, lastt2);
            if (ttmp >= nowk + 1) {
                pc[j] = nowk;
                vis[nowk] = true;
                lastt1 = j;
                flag = true;
                break;
            }
        }*/


        if (!flag) {
            lbound = lastt2 + 1;
            rbound = n - 1;
            while (lbound < rbound) {
                mid = (lbound + rbound) >> 1;
                ttmp = query(lastt1, mid);
                if (ttmp >= nowk + 1)
                    rbound = mid;
                else
                    lbound = mid + 1;
            }
            pc[lbound] = nowk;
            vis[nowk] = true;
            lastt2 = lbound;
            meml[memlen++] = lastt2;
            ttmp = query(lastt1, lbound);
            memk[memlen - 1] = ttmp - 1;

            /*for (int j = lastt2 + 1;j < n;j++) {
                ttmp = query(lastt1, j);
                if (ttmp >= nowk + 1) {
                    pc[j] = nowk;
                    vis[nowk] = true;
                    lastt2 = j;
                    break;
                }
            }*/
        }

        //for (int i = 0;i < n;i++)
            //cout << pc[i] << ' ';
        //cout << endl << endl;
    }

    chosslen = 0;
    for (int i = 0;i < n;i++) {
        if (!vis[i]) {
            chosss[chosslen++] = i;
        }

    }
    loclen = 0;
    for (int i = 0;i < n;i++) {
        if (pc[i] == -1) {
            loca[loclen++] = i;
        }

    }
    for (int i = 0;i + 1 < loclen;i++) {
        jjum[loca[i]] = loca[i + 1];
    }

    jjum[loca[loclen - 1]] = n + 1;
    //cout << chosss[0] << endl;

    if (meml[memlen - 1] == 0) {
        meml[memlen++] = n - 1;
        memk[memlen - 1] = n;
    }

    else {
        meml[memlen++] = 0;
        memk[memlen - 1] = n;
    }

    bool cccc = true;
    if (meml[0] > meml[1]) {
        tttmp = meml[1];
        meml[1] = meml[0];
        meml[0] = tttmp;
    }
    lastt1 = min(meml[0], meml[1]);
    lastt2 = max(meml[0], meml[1]);
    nowk = 0;

    for (int i = 1;i < memlen;i++) {
        //cout << lastt1 << ' ' << lastt2 << endl;
        //int uuuu = lastt1;
        //for (;uuuu < n && pc[uuuu] != -1;uuuu++) {
            //if (uuuu + 1 >= n && pc[uuuu] != -1)
                //break;
        //}
        //if (pc[uuuu] == -1) {





        if (cccc) {
            for (int j = meml[i - 1];j <= lastt2;) {
                if (pc[j] == -1) {
                    pc[j] = chosss[nowk];
                    nowk++;
                    j = jjum[j];
                }
                else {
                    j++;
                }

                //else
                    //j++;
            }
        }
        else {
            for (int j = lastt1;j <= meml[i - 1];) {
                if (pc[j] == -1) {
                    pc[j] = chosss[nowk];
                    nowk++;
                    j = jjum[j];
                }
                else {
                    j++;
                }
            }
        }





            /*for (int j = lastt1;j <= lastt2;j++) {
                    if (pc[j] == -1) {
                        if (chosss[nowk] > memk[i])
                            break;
                        pc[j] = chosss[nowk];
                        nowk++;
                        if (j == loca[loclen - 1])
                            break;
                    }


            }*/

        if (i + 1 < memlen) {
            if (meml[i + 1] >= lastt2) {
                lastt2 = meml[i + 1];
                cccc = true;
            }

            else if (meml[i + 1] <= lastt1) {
                lastt1 = meml[i + 1];
                cccc = false;
            }

        }

    }
    //cout << meml[memlen - 2];
    //cout << memk[memlen - 1] << endl << endl;
    if (nowk < chosslen) {
            //cout << "YY";
        for (int i = 0;i < n;i++) {
            if (pc[i] == -1) {
                pc[i] = chosss[nowk];
                nowk++;
            }
        }
    }

    //for (int i = 0;i < n;i++)
        //if (pc[i] == -1)
            //cout << "OJOJ" << i << endl;

    //for (int i = 0;i < n;i++)
        //cout << pc[i] << ' ';

    return pc;
}