#include "DxLib.h"
#include <time.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // 画面サイズを横800、縦600、32bitカラーに設定
    SetGraphMode(800, 600, 32);
    // ウィンドウモードで起動
    ChangeWindowMode(TRUE);

    // DxLibの初期化処理
    if (DxLib_Init() == -1) return -1;

    // 描画先を裏画面に設定（ダブルバッファリングで画面のちらつきを防止）
    SetDrawScreen(DX_SCREEN_BACK);

    // 文字のサイズと行間の設定
    int fontSize = 16;
    int fontSpacing = 18; // 縦方向の改行幅
    SetFontSize(fontSize);

    // 色の定義（RGB）
    unsigned int white = GetColor(255, 255, 255); // 通常の星や文字用
    unsigned int green = GetColor(100, 255, 100); // 操作説明用
    unsigned int yellow = GetColor(255, 255, 100); // タイトル・通知用

    int lines = 5;            // 段数を格納する変数（初期値5）
    bool isInputMode = true;   // 最初は入力モードからスタート

    // メインループ（ウィンドウの×ボタンが押されるまでループ）
    while (ProcessMessage() == 0 && ClearDrawScreen() == 0) {

        // -------------------------------------------------------------------------
        // 【1】 数値入力モードの処理
        // -------------------------------------------------------------------------
        if (isInputMode) {
            // 入力画面のUI描画
            DrawString(30, 30, "================================================", white);
            DrawString(30, 60, "  星の数（段数）を入力してください (1 〜 15)", yellow);
            DrawString(30, 90, "================================================", white);
            ScreenFlip(); // 画面を更新

            // 画面上で数値を入力（座標 50, 130、最大2桁、キャンセル不可、マイナス不可）
            lines = KeyInputNumber(50, 130, 15, FALSE, FALSE);

            // 画面外への突き抜けやバグを防ぐための安全制限（ガード処理）
            if (lines < 1)  lines = 1;
            if (lines > 15) lines = 15;

            // 入力が完了したら描画モードに切り替える
            isInputMode = false;
            ClearDrawScreen();
        }

        // -------------------------------------------------------------------------
        // 【2】 6パターンの図形描画処理（描画モード時）
        // -------------------------------------------------------------------------

        // ---- ◆ 上段の描画 (Y座標: 10〜) ----

        // 1. 左下が直角の直角三角形
        DrawString(10, 10, "1. 左下直角", white);
        for (int i = 0; i < lines; i++) {
            for (int j = 0; j <= i; j++) {
                DrawString(10 + j * fontSize, 30 + i * fontSpacing, "★", white);
            }
        }

        // 2. 左上が直角の直角三角形
        DrawString(270, 10, "2. 左上直角", white);
        for (int i = 0; i < lines; i++) {
            for (int j = 0; j < lines - i; j++) {
                DrawString(270 + j * fontSize, 30 + i * fontSpacing, "★", white);
            }
        }

        // 3. ピラミッド（正ピラミッド）
        DrawString(540, 10, "3. ピラミッド", white);
        for (int i = 0; i < lines; i++) {
            int stars = i * 2 + 1; // 1, 3, 5, 7... 奇数個増える
            for (int j = 0; j < stars; j++) {
                // 中央揃えにするため、段数(i)に応じて開始位置を左にずらす
                int startX = 540 + (lines - 1 - i + j) * fontSize;
                DrawString(startX, 30 + i * fontSpacing, "★", white);
            }
        }

        // ---- ◆ 下段の描画 (Y座標: 310〜) ----

        // 4. 右下が直角の直角三角形
        DrawString(10, 310, "4. 右下直角", white);
        for (int i = 0; i < lines; i++) {
            for (int j = 0; j <= i; j++) {
                // 右側を揃えるため、空白分だけ右にずらす
                int startX = 10 + (lines - 1 - i + j) * fontSize;
                DrawString(startX, 330 + i * fontSpacing, "★", white);
            }
        }

        // 5. 右上が直角の直角三角形
        DrawString(270, 310, "5. 右上直角", white);
        for (int i = 0; i < lines; i++) {
            for (int j = 0; j < lines - i; j++) {
                // 下に行くほど開始位置を右にずらす
                int startX = 270 + (i + j) * fontSize;
                DrawString(startX, 330 + i * fontSpacing, "★", white);
            }
        }

        // 6. 逆ピラミッド
        DrawString(540, 310, "6. 逆ピラミッド", white);
        for (int i = 0; i < lines; i++) {
            int stars = (lines - i) * 2 - 1; // 上ほど多く、下ほど少ない
            for (int j = 0; j < stars; j++) {
                // 下に行くほど開始位置を右にずらす
                int startX = 540 + (i + j) * fontSize;
                DrawString(startX, 330 + i * fontSpacing, "★", white);
            }
        }

        // -------------------------------------------------------------------------
        // 【3】 操作説明UIおよびキー入力判定
        // -------------------------------------------------------------------------
        // 画面最下部に操作ガイドを表示
        DrawString(10, 560, "[R]キー: 段数を再入力(リセット)   [S]キー: 画面を画像保存   [ESC]キー: 終了", green);

        // --- Rキー：リセット機能 ---
        if (CheckHitKey(KEY_INPUT_R) == 1) {
            isInputMode = true; // フラグを戻して入力画面を再度呼び出す
            WaitTimer(300);     // キーの押しっぱなしによる連続反応を防ぐウェイト
        }

        // --- Sキー：スクリーンショット画像保存機能 ---
        if (CheckHitKey(KEY_INPUT_S) == 1) {
            // 現在の時間を取得して重複しないファイル名を作成
            time_t now = time(NULL);
            struct tm* pnow = localtime(&now);
            char filename[64];

            // 例: screenshot_20260612_153000.png のようなファイル名になる
            sprintf(filename, "screenshot_%04d%02d%02d_%02d%02d%02d.png",
                pnow->tm_year + 1900, pnow->tm_mon + 1, pnow->tm_mday,
                pnow->tm_hour, pnow->tm_min, pnow->tm_sec);

            // 画面の左上(0,0)から右下(800,600)までの全範囲をPNG保存
            SaveDrawScreenToPNG(0, 0, 800, 600, filename);

            // 画面上に保存完了の通知を一瞬表示
            DrawString(10, 535, "画像を保存しました！", yellow);
            ScreenFlip();
            WaitTimer(1000); // 1秒間だけ通知画面で一時停止する
        }

        // 裏画面に描画した内容を実際のディスプレイに反映
        ScreenFlip();

        // --- ESCキー：アプリケーション終了 ---
        if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) break;
    }

    // DxLibの終了処理（メモリ解放など）
    DxLib_End();
    return 0;
}
