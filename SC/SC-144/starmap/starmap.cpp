#include "starmap.h"
#include <cstdio>
const int N = 505, P = N * N + 5;
void init(int c, int t) {
    return;
}
int e[N][N];
std::vector < int > ans[P], tt, tans;
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= n; j++) {
            e[i][j] = 0;
        }
    }
    for(int i = 1; i <= p; i++) {
        ans[i].clear();
        ans[i].shrink_to_fit();
    }
    for(int i = 0; i < m; i++) {
        e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
    }
    if(k == 2) {
        report(n * (n - 1) / 2);
        for(int i = 1; i <= n; i++) {
            for(int j = i + 1; j <= n; j++) {
                if(!e[i][j]) {
                    invert(std::vector<int>{i, j});
                }
            }
        }
        return ;
    } else if(k == 3) {
        int id = 0;
        while(id < p) {
            // fprintf(stderr, "%d\n", id);
            bool fla = 0;
            for(int x = 1; x <= n; x++) {
                for(int y = x + 1; y <= n; y++) {
                    for(int z = y + 1; z <= n; z++) {
                        if(e[x][y] + e[y][z] + e[z][x] <= 0) {
                            id++;
                            ans[id].push_back(x);
                            ans[id].push_back(y);
                            ans[id].push_back(z);
                            e[x][y] ^= 1;
                            e[y][x] ^= 1;
                            e[x][z] ^= 1;
                            e[z][x] ^= 1;
                            e[z][y] ^= 1;
                            e[y][z] ^= 1;
                            fla = 1;
                            break;
                        }
                    }
                    if(fla) break;
                }
                if(fla) break;
            }
            if(fla) continue;
            for(int x = 1; x <= n; x++) {
                for(int y = x + 1; y <= n; y++) {
                    for(int z = y + 1; z <= n; z++) {
                        if(e[x][y] + e[y][z] + e[z][x] <= 1) {
                            id++;
                            ans[id].push_back(x);
                            ans[id].push_back(y);
                            ans[id].push_back(z);
                            e[x][y] ^= 1;
                            e[y][x] ^= 1;
                            e[x][z] ^= 1;
                            e[z][x] ^= 1;
                            e[z][y] ^= 1;
                            e[y][z] ^= 1;
                            fla = 1;
                            break;
                        }
                    }
                    if(fla) break;
                }
                if(fla) break;
            }
            if(!fla) break;
        }
        int anscnt = 0;
        for(int i = 1; i <= n; i++) {
            for(int j = i + 1; j <= n; j++) {
                anscnt += e[i][j];
            }
        }
        report(anscnt);
        for(int i = 1; i <= id; i++) invert(ans[i]);
        // fprintf(stderr, "asdf\n");
        return ;
    } else if(n <= 18) {
        int id = 0;
        while(id < p / 4) {
            // fprintf(stderr, "%d\n", id);
            bool fla = 0;
            for(int x = 1; x <= n; x++) {
                for(int y = 1; y <= n; y++) {
                    if(y == x) continue;
                    for(int z = 1; z <= n; z++) {
                        if(z == y || z == x) continue;
                        for(int t = 1; t <= n; t++) {
                            if(t == x || t == y || t == z) continue;
                            if(e[x][y] + e[y][z] + e[z][t] + e[t][x] <= 0) {
                                id++;
                                ans[id].push_back(x);
                                ans[id].push_back(y);
                                ans[id].push_back(z);
                                ans[id].push_back(t);
                                e[x][y] ^= 1;
                                e[y][x] ^= 1;
                                e[y][z] ^= 1;
                                e[z][y] ^= 1;
                                e[z][t] ^= 1;
                                e[t][z] ^= 1;
                                e[x][t] ^= 1;
                                e[t][x] ^= 1;
                                fla = 1;
                                break;
                            }
                        }
                        if(fla) break;
                    }
                    if(fla) break;
                }
                if(fla) break;
            }
            if(fla) continue;
            for(int x = 1; x <= n; x++) {
                for(int y = 1; y <= n; y++) {
                    if(y == x) continue;
                    for(int z = 1; z <= n; z++) {
                        if(z == y || z == x) continue;
                        for(int t = 1; t <= n; t++) {
                            if(t == x || t == y || t == z) continue;
                            if(e[x][y] + e[y][z] + e[z][t] + e[t][x] <= 1) {
                                id++;
                                ans[id].push_back(x);
                                ans[id].push_back(y);
                                ans[id].push_back(z);
                                ans[id].push_back(t);
                                e[x][y] ^= 1;
                                e[y][x] ^= 1;
                                e[y][z] ^= 1;
                                e[z][y] ^= 1;
                                e[z][t] ^= 1;
                                e[t][z] ^= 1;
                                e[x][t] ^= 1;
                                e[t][x] ^= 1;
                                fla = 1;
                                break;
                            }
                        }
                        if(fla) break;
                    }
                    if(fla) break;
                }
                if(fla) break;
            }
            if(!fla) break;
            // if(fla) continue;
            // for(int x = 1; x <= n; x++) {
            //     for(int y = 1; y <= n; y++) {
            //         if(y == x) continue;
            //         for(int z = 1; z <= n; z++) {
            //             if(z == y || z == x) continue;
            //             for(int t = 1; t <= n; t++) {
            //                 if(t == x || t == y || t == z) continue;
            //                 if(e[x][y] + e[y][z] + e[z][t] + e[t][x] <= 2) {
            //                     id++;
            //                     ans[id].push_back(x);
            //                     ans[id].push_back(y);
            //                     ans[id].push_back(z);
            //                     ans[id].push_back(t);
            //                     e[x][y] ^= 1;
            //                     e[y][x] ^= 1;
            //                     e[y][z] ^= 1;
            //                     e[z][y] ^= 1;
            //                     e[z][t] ^= 1;
            //                     e[t][z] ^= 1;
            //                     e[x][t] ^= 1;
            //                     e[t][x] ^= 1;
            //                     fla = 1;
            //                     break;
            //                 }
            //             }
            //             if(fla) break;
            //         }
            //         if(fla) break;
            //     }
            //     if(fla) break;
            // }
            // if(fla) continue;
            // for(int x = 1; x <= n; x++) {
            //     for(int y = 1; y <= n; y++) {
            //         if(y == x) continue;
            //         for(int z = 1; z <= n; z++) {
            //             if(z == y || z == x) continue;
            //             for(int t = 1; t <= n; t++) {
            //                 if(t == x || t == y || t == z) continue;
            //                 if(e[x][y] + e[y][z] + e[z][t] + e[t][x] <= 3) {
            //                     id++;
            //                     ans[id].push_back(x);
            //                     ans[id].push_back(y);
            //                     ans[id].push_back(z);
            //                     ans[id].push_back(t);
            //                     e[x][y] ^= 1;
            //                     e[y][x] ^= 1;
            //                     e[y][z] ^= 1;
            //                     e[z][y] ^= 1;
            //                     e[z][t] ^= 1;
            //                     e[t][z] ^= 1;
            //                     e[x][t] ^= 1;
            //                     e[t][x] ^= 1;
            //                     fla = 1;
            //                     break;
            //                 }
            //             }
            //             if(fla) break;
            //         }
            //         if(fla) break;
            //     }
            //     if(fla) break;
            // }
            // if(fla) continue;
            // for(int x = 1; x <= n; x++) {
            //     for(int y = 1; y <= n; y++) {
            //         if(y == x) continue;
            //         for(int z = 1; z <= n; z++) {
            //             if(z == y || z == x) continue;
            //             for(int t = 1; t <= n; t++) {
            //                 if(t == x || t == y || t == z) continue;
            //                 if(e[x][y] + e[y][z] + e[z][t] + e[t][x] <= 4) {
            //                     id++;
            //                     ans[id].push_back(x);
            //                     ans[id].push_back(y);
            //                     ans[id].push_back(z);
            //                     ans[id].push_back(t);
            //                     e[x][y] ^= 1;
            //                     e[y][x] ^= 1;
            //                     e[y][z] ^= 1;
            //                     e[z][y] ^= 1;
            //                     e[z][t] ^= 1;
            //                     e[t][z] ^= 1;
            //                     e[x][t] ^= 1;
            //                     e[t][x] ^= 1;
            //                     fla = 1;
            //                     break;
            //                 }
            //             }
            //             if(fla) break;
            //         }
            //         if(fla) break;
            //     }
            //     if(fla) break;
            // }
            // if(!fla) break;
        }
        int anscnt = 0;
        for(int i = 1; i <= n; i++) {
            for(int j = i + 1; j <= n; j++) {
                anscnt += e[i][j];
            }
        }
        report(anscnt);
        // fprintf(stderr, "%d  %d\n", anscnt, id);
        for(int i = 1; i <= id; i++) {
            tt.clear();
            for(int j = 1; j <= k - 2; j++) {
                for(int t = 1; t <= n; t++) {
                    bool fla = 0;
                    for(int j : ans[i]) if(j == t) fla = 1;
                    for(int j : tt) if(j == t) fla = 1;
                    if(!fla) {
                        tt.push_back(t);
                        break;
                    }
                }
            }
            {
                tans.clear();
                tans.push_back(ans[i][0]);
                tans.push_back(ans[i][1]);
                for(int j : tt) tans.push_back(j);
                // for(int j : tans) fprintf(stderr, "%d ", j);
                // fprintf(stderr, "\n");
                invert(tans);
            }
            {
                tans.clear();
                tans.push_back(ans[i][1]);
                tans.push_back(ans[i][2]);
                for(int j : tt) tans.push_back(j);
                // for(int j : tans) fprintf(stderr, "%d ", j);
                // fprintf(stderr, "\n");
                invert(tans);
            }
            {
                tans.clear();
                tans.push_back(ans[i][2]);
                tans.push_back(ans[i][3]);
                for(int j : tt) tans.push_back(j);
                // for(int j : tans) fprintf(stderr, "%d ", j);
                // fprintf(stderr, "\n");
                invert(tans);
            }
            {
                tans.clear();
                tans.push_back(ans[i][3]);
                tans.push_back(ans[i][0]);
                for(int j : tt) tans.push_back(j);
                // for(int j : tans) fprintf(stderr, "%d ", j);
                // fprintf(stderr, "\n");
                invert(tans);
            }
            // for(int j : ans[i]) fprintf(stderr, "%d ", j);
            // fprintf(stderr, "\n");
            // invert(ans[i]);
        }
        // fprintf(stderr, "asdf\n");
        return ;
    } else {
        report(n * (n - 1) / 2);
    }
}
