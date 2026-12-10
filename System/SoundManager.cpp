#include "SoundManager.h"
#include<array>

#include"DxLib.h"
#include<cassert>
#include"../Utility/Loader/DataLoader.h"

namespace {

    //サウンド素材のファイルパスのファイルパス
    const char* const RESOURCE_FILE_PATH_DATA_FILE_PATH = ".\\Data\\Sound\\SoundFilePathData.csv";

    //音量のデフォルト
    constexpr int DEFAULT_VOLUME = 160;

    //フェードの速度
    constexpr float FADE_SPEED = 120;

}

SoundManager::SoundManager() :
    m_bgmHandles(),
    m_seHandles(),
    m_filePathData(),
    m_isLoaded(false),
    m_currentVolume(DEFAULT_VOLUME),
    m_nextVolume(0),
    m_currentBgmHandle(-1),
    m_nextBgmHandle(-1),
    m_fadeState(FadeState::None)
{
    //初期化
    m_bgmHandles.fill(-1);
    //初期化
    m_seHandles.fill(-1);
}

SoundManager& SoundManager::GetInstance()
{
    //インスタンスを生成
    static SoundManager instance;

    return instance;

}

void SoundManager::Init()
{
    //読み込んでいたらスルー
    if (m_isLoaded)return;

    //ファイルパスデータの読み込み
    LoadFilePath();
    //音の読み込み
    LoadBgm();
    LoadSe();

    //読み込み完了
    m_isLoaded = true;

}

void SoundManager::End()
{
    //BGMの破棄
    for (auto& bgm : m_bgmHandles) {
        //BGMの破棄
        DeleteSoundMem(bgm);
        bgm = -1;
    }
    //SEの破棄
    for (auto& se : m_seHandles) {
        //SEの破棄
        DeleteSoundMem(se);
        se = -1;
    }

    m_isLoaded = false;

}

void SoundManager::PlayBGM(Sound::BGM bgm)
{

    int index = static_cast<int>(bgm);

    if (m_bgmHandles[index] == -1)return;

    //再生されていなかったらフェードイン
    if (m_currentBgmHandle == -1) {
        //BGMハンドルをセット
        m_currentBgmHandle = m_bgmHandles[index];

        //フェードインに入る
        StartFadeIn();

        return;
    }

    //次に再生するBGMをセット
    m_nextBgmHandle = m_bgmHandles[index];
    //次に再生するBGMの再生
    PlaySoundMem(m_nextBgmHandle, DX_PLAYTYPE_LOOP);

    //フェードアウトに入る
    m_fadeState = FadeState::CrossFade;

}

void SoundManager::StopBgm()
{
    //再生していなかったらスルー
    if (m_currentBgmHandle == -1)return;
    //BGMを停止
    StopSoundMem(m_currentBgmHandle);
    //再生されていない状態にする
    m_currentBgmHandle = -1;

}

void SoundManager::PlaySe(Sound::SE se)
{
    //SEの番号
    int index = static_cast<int>(se);

    //読み込みがされていなければリターン
    if (m_seHandles[index] == -1)return;

    //SEの再生
    PlaySoundMem(m_seHandles[index], DX_PLAYTYPE_BACK);

}

void SoundManager::UpdateFade(float deltaTime)
{

    if (m_fadeState == FadeState::None)return;

    switch (m_fadeState)
    {
    case SoundManager::FadeState::None:

        break;

    case SoundManager::FadeState::In:
        UpdateFadeIn(deltaTime);
        break;

    case SoundManager::FadeState::CrossFade:
        UpdateCrossFade(deltaTime);
        break;

    default:

        break;

    }

}

void SoundManager::LoadFilePath()
{
    //ファイルパスデータの読み込み
    auto filePathDataList = DataLoader::LoadMasterData<SoundFilePathData>(RESOURCE_FILE_PATH_DATA_FILE_PATH);

    for (const auto& filePathData : filePathDataList) {
        //IDでのデータ設定
        m_filePathData[filePathData.ID] = filePathData;
    }

}

void SoundManager::LoadBgm()
{
    //BGMの読み込み、初期化
    for (int i = 0; i < m_bgmHandles.size();i++) {
        //BGMのハンドル
        int bgm = m_bgmHandles[i];

        //データを探す
        auto it = m_filePathData.find(i);
        //見つからなかったら
        if (it == m_filePathData.end()) {
            assert(false && "BGMのデータのIDが見つかりません");
            continue;
        }

        //BGMの読み込み
        bgm = LoadSoundMem(it->second.filePath.c_str());

        //読み込みが失敗していたら警告
        assert(bgm != -1);
        //音量の調整
        ChangeVolumeSoundMem(DEFAULT_VOLUME, bgm);

    }

}

void SoundManager::LoadSe()
{

    //SEの読み込み、初期化
    for (int i = 0; i < m_seHandles.size(); i++) {
        //SEのハンドル
        int se = m_seHandles[i];
        //データを探す
        auto it = m_filePathData.find(i + SoundFilePathDataConst::SE_ID_OFF_SET);
        //見つからなかったら
        if (it == m_filePathData.end()) {
            assert(false && "SEのデータのIDが見つかりません");
            continue;
        }

        //SEの読み込み
        se = LoadSoundMem(it->second.filePath.c_str());

        //読み込みが失敗していたら警告
        assert(se != -1);
        //音量の調整
        ChangeVolumeSoundMem(DEFAULT_VOLUME, se);
    }

}

void SoundManager::UpdateFadeIn(float deltaTime)
{

    //音量を少しずつ上げる
    m_currentVolume += FADE_SPEED * deltaTime;
    //音量を設定
    ChangeVolumeSoundMem(m_currentVolume, m_currentBgmHandle);

    //設定した音量になったら
    if (m_currentVolume >= DEFAULT_VOLUME) {
        //デフォルトの音量に設定する
        m_currentVolume = DEFAULT_VOLUME;
        //音量を設定
        ChangeVolumeSoundMem(m_currentVolume, m_currentBgmHandle);
        //フェード状態を変更
        m_fadeState = FadeState::None;

    }

}

void SoundManager::UpdateCrossFade(float deltaTime)
{
    //今のBGMを少しずつ下げる
    m_currentVolume -= FADE_SPEED * deltaTime;
    //次のBGMを少しずつ上げる
    m_nextVolume = DEFAULT_VOLUME - m_currentVolume;
    //音量を変更
    ChangeVolumeSoundMem(static_cast<int>(m_currentVolume), m_currentBgmHandle);
    ChangeVolumeSoundMem(static_cast<int>(m_nextVolume), m_nextBgmHandle);

    //音が0になったら
    if (m_currentVolume <= 0) {
        //古いBGMを停止
        StopSoundMem(m_currentBgmHandle);

        //次のBGMを現在BGMとしてセット
        m_currentBgmHandle = m_nextBgmHandle;
        m_nextBgmHandle = -1;

        //音量をデフォルトに設定
        m_currentVolume = DEFAULT_VOLUME;
        ChangeVolumeSoundMem(m_currentVolume, m_currentBgmHandle);
        //音量をリセット
        m_nextVolume = 0;

        //フェード状態を変更
        m_fadeState = FadeState::None;

    }

}

void SoundManager::StartFadeIn()
{

    //音量を0にする
    m_currentVolume = 0;
    //音楽を再生
    PlaySoundMem(m_currentBgmHandle, DX_PLAYTYPE_LOOP);
    //フェードの状態を変更
    m_fadeState = FadeState::In;

}
