#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 * [RULES]
 * - カードは最大３回引ける
 * - カードの数字は1~13
 * - 1は特殊カードで、11にすることもできる
 * - 21を超えるとバースト
 * - NPCの点数は15~21固定
 * - 21に近いほうが勝ち
 */

// TIPS:
// Magic Numberをなるべく減らす
// 積極的に定数を宣言することでコードが見易くなることも多い
// 後々enumも使えると良いかも
#define MAX_DRAWS 3
#define GOAL_SCORE 21

// func prototype declaration
void battle(int score);
int draw_card(void);
int choose_ace_value(void);
void play_game(void);

// TIPS:
// mainはなるべく薄く
// 今回のコードくらいの短さならここまでしなくても良いが...
int main(void) {

    // rand init
    // TIPS: srandは一回で良い.
    srand((unsigned int)time(NULL));

    // ルール説明
    printf("カードは三回まで引くことができます。\n");
    printf("もう一枚引きたいときは1\n");
    printf("これで勝負したいときは0を入力してください\n\n");

    // ゲームの進行
    play_game();

    return 0;
}

void play_game(void) {
    /*
     * TIPS:
     * むやみに大量の変数を定義しない.
     * 今回だと結局合計値だけが必要になる為、scoreがあれば十分.
     * 
     * 変数の名前は特に気をつける. 長くなっても、わかりやすい(というか説明的)名前のほうが良い
     * 今回は要らないが、Array(配列)やstruct(構造体)を使うことで整理されたりもする.
     *
     * 変数名/関数名はsnake_caseかcamelCaseに統一すると良い(人によって流儀あり)
     */
    int score = 0; // 自分の合計数値
    int draw_count = 0; // カードを引いた数
    int choice;

    while (draw_count < MAX_DRAWS) {
        // カードを引く
        score += draw_card();
        draw_count++;

        printf("現在の点数: %d\n", score);
        printf("引いた回数: %d回\n", draw_count);

        // ゲームは３回
        if (draw_count == MAX_DRAWS) {
            printf("3回カードを引いたため勝負します\n");
            break;
        }

        printf("もう一枚引きますか？（1 or 0）\n");

        // TIPS: 
        // scanf戻り値チェック
        // 0なら無効, 1なら成功
        // ADVANCED:
        //  本当は入力bufferの中身を捨てたりするが、今はそこまでしなくて良い
        if (scanf("%d", &choice) != 1) {
            break; // 入力エラー時は終了
        }

        // 引くかどうか
        if (choice == 0) {
            break;
        } else if (choice != 1) {
            printf("無効な入力です\n");
            break;
        }
    }

    battle(score);
}

// NPCとバトル
void battle(int score) {
    // NPC's SCORE: 15~21
    int npc = rand() % 7 + 15;

    printf("\nあなたの点数: %d\n", score);
    printf("相手の点数: %d\n", npc);

    // 勝負判定
    if (score > GOAL_SCORE) {
        printf("21を超えたため負けです\n");
    } else if (score > npc) {
        printf("あなたの勝ちです\n");
    } else if (score < npc) {
        printf("あなたの負けです\n");
    } else {
        printf("引き分けです\n");
    }
}

// カードを引き値(int)を返す関数
int draw_card(void) {
    // 1~13
    int card = rand() % 13 + 1;

    // QUESTION: BlackJackなら11以上は10にしないのか？
    /*
     * if (card > 10) {
            card = 10;
        }
     */

    printf("あなたの引いたカードは%dです\n", card);

    // 1のときは特殊ルール
    if (card == 1) {
        return choose_ace_value();
    }

    return card;
}

/*
TIPS:
1. 関数の名前はなるべく英語で、かつ何をするかわかりやすい名前にする.
2. 元のコードに変数dがあったが不要. いらない変数を定義しない.
3. 基本的に1つの関数は1つのことだけをする.
4. 早期returnするとシンプルになることも多い.
*/
// 1が出た時に1or11を選ぶ関数
int choose_ace_value(void) {
    // TIPS: 安全の為変数を初期化しておく癖があると良い
    // 場合によるので絶対ではないけど...
    int n = 0;

    printf("1か11を選んでください\n");
    if (scanf("%d", &n) != 1) {
        return 1; // 入力がエラーならデフォルトで１
    }

    // TIPS: 論理式を使うとシンプルになることも多い
    // 元のコードの最終条件にelse ifを使っていたが、elseで十分
    if (n == 11 || n == 1) {
        return n;
    }

    printf("指定外の数字が入力されたため1になりました\n");
    return 1;
}
