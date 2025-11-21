#include<bits/stdc++.h>
using namespace std;

class student{
public:
    string id;
    string name;
    vector<int> mark;
    double avrg;
    student(string n0, string n, int n1, int n2, int n3){
        id = n0;
        name = n;
        mark = vector<int>(4, 0);
        mark[1] = n1;
        mark[2] = n2;
        mark[3] = n3;
        avrg = (n1 + n2 + n3) / 3.0;
    }
};
vector<student> stu;

class compare {
public:
    int mode;
    compare(int m = 0) : mode(m) {}
    bool operator()(const student &a, const student &b) const {
        if (mode == 0) return a.avrg > b.avrg;
        else return a.mark[mode] > b.mark[mode];
    }
};

void printstu(student &x){
    cout << x.id << ' ' << setw(4) << x.name << ' ';
    for(int i = 1; i <= x.mark.size() - 1; i++){
        cout << x.mark[i] << ' ';
    }
    printf("%.2lf\n", x.avrg);
}

int main(){
    //freopen("exp7_input.txt", "r", stdin);
    ifstream fin("exp7_input.txt");
    freopen("exp7_output.txt", "w", stdout);
    string temp;
    int N = 0;
    while(fin >> temp){
        int n1, n2, n3;
        string n;
        fin >> n >> n1 >> n2 >> n3;
        stu.push_back(student(temp, n, n1, n2, n3));
        N++;
    }//input part

    for(int i = 0; i <= 3; i++){
        sort(stu.begin(), stu.end(), compare(i));
        if(i == 0){
            printf("以平均分排序:\n");
            for(auto x : stu){
                printstu(x);
            }
        }
        else{
            printf("以第%d门课程排序:\n", i);
            for(auto x : stu){
                printstu(x);
            }
        }
        cout << endl;
    }
    /*sort(stu.begin(), stu.end(), compare());

    for(auto x : stu){
        printstu(x);
    }*/

    double c_avrg;
    int c_max, c_min, t0, t60, t70, t80, t90;
    for(int k = 1; k <= 3; k++){
        c_avrg = 0;
        c_min = 100;
        c_max = t0 = t60 = t70 = t80 = t90 = 0;
        for(int i = 0; i < N; i++){
            int tempmark = stu[i].mark[k];
            c_avrg += tempmark;
            c_max = max(c_max, tempmark);
            c_min = min(c_min, tempmark);
            if(tempmark < 60) t0++;
            else if(tempmark < 70) t60++;
            else if(tempmark < 80) t70++;
            else if(tempmark < 90) t80++;
            else t90++;
        }
        c_avrg /= (double)N;
        printf("课程%d:\n", k);
        printf("平均成绩:%-3.2lf 最高分:%-3d 最低分:%-3d 不及格人数:%-2d\n"
            "60~69分人数:%-2d 70~79分人数:%-2d 80~89分人数:%-2d 90分以上人数:%-2d\n\n",
            c_avrg, c_max, c_min, t0, t60, t70, t80, t90);
    }
    //return 0;
    while(cin >> temp){
        int flag = 0;
        for(int i = 0; i < N; i++){
            if(stu[i].name == temp){
                printstu(stu[i]);
                flag++;
            }
        }
        if(flag == 0){
            cout << "Error:NotFound\n";
        }
        else if(flag > 1){
            cout << "input id:\n";
            string tempstr;
            cin >> tempstr;
            for(int j = 0; j < N; j++){
                if(stu[j].name == temp && stu[j].id == tempstr){
                    printstu(stu[j]);
                    break;
                }
            }
        }
    }
}