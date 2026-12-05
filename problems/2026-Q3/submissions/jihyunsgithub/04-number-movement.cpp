#include <vector>
#include <stack>

using namespace std;

vector<int> solution(vector<int> numbers){
    int L = 0; // 왼쪽을 탈출한 수의 개수
    int R = 0; // 오른쪽으로 탈출한 수의 개수

    //겹친다 => 안겹칠떄까지 이동 필요
    //안 겹친다 => 양수와 음수 개수를 각각 R과 L에 더함.
    //즉, 앞으로 수가 겹칠지 안 겹칠지 확인하는 것이 중요.

    //겹치는가? 짝수 인덱스는 짝수 인덱스에 있는 수와 만날 수 있음 (홀수도 동일)
    //+ 양수는 왼쪽에 음수는 오른쪽에 있어야 만남
    int N = numbers.size();
    //짝수인덱스 검사 후 홀수 인덱스 검사
     for (int p = 0; p < 2; p++) {
        stack<int> st;

        for (int i = p; i < N; i += 2) {
            int num = numbers[i];

            if (num == 0)
                continue;
            //연속 출돌 처리를 위해 -> 스택 사용
            //충돌 처리
            while (!st.empty() &&
                   st.top() > 0 &&
                   num < 0) {

                num += st.top();
                st.pop();
            }
            //소멸하지 않은 숫자 저장
            if (num != 0) {
                st.push(num);
            }
        }

        // 최종적으로 살아남은 숫자의 개수 계산
        while (!st.empty()) {
            if (st.top() > 0) {
                R++;
            }
            else if (st.top() < 0) {
                L++;
            }

            st.pop();
        }
    }

    vector<int> answer;
    answer.push_back(L);
    answer.push_back(R);

    return answer;
}