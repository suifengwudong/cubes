#include "Game.h"

#include "Audio.h"
#include "SaveStore.h"

#include <algorithm>

namespace
{
using Clock = std::chrono::steady_clock;

// 加减号按钮每行之间的间隔
constexpr int STEP_ROW_HEIGHT = STEADY_BUTTON_HEIGHT + 35;

void EnterStage(GameState& game, StageId stage);
void StartRun(GameState& game);
void ResumeRun(GameState& game);
void PauseRun(GameState& game);
void EndRun(GameState& game);
void LoadSlot(GameState& game, int slot);
void SaveActiveSlot(GameState& game);
void SpawnPiece(GameState& game);

// 棋盘内容发生变化，让渲染器重建缓存
void TouchBoard(GameState& game)
{
    ++game.boardRevision;
}

// 清除按下边沿，避免切场景时残留的按键立即生效
void ClearInputEdges(GameState& game)
{
    game.input.up = false;
    game.input.down = false;
    game.input.left = false;
    game.input.right = false;
    game.input.space = false;
    game.input.escape = false;
    game.input.gadgetRow = false;
    game.input.gadgetColumn = false;
    game.input.gadgetArea = false;
}

int Power(int base, int exponent)
{
    int result = 1;
    for (int i = 0; i < exponent; ++i)
        result *= base;
    return result;
}

void AddDirectionButton(GameState& game, ButtonId id, int x, int y, ButtonDraw draw)
{
    game.buttons.push_back(MakeButton(id, nullptr, x, y, DIRECTION_BUTTON_WIDTH, DIRECTION_BUTTON_HEIGHT,
                                      DIRECTION_BUTTON_WIDTH, DIRECTION_BUTTON_HEIGHT, draw));
}

void AddReturnButton(GameState& game)
{
    game.buttons.push_back(MakeButton(ButtonId::Return, game.bitmaps.returnIcon,
                                      BUTTON_RETURN_X, BUTTON_RETURN_Y,
                                      BUTTON_ICON_SIZE, BUTTON_ICON_SIZE, 70, 70));
}

void BuildStartScene(GameState& game)
{
    game.buttons.clear();
    game.ticks.clear();

    game.buttons.push_back(MakeButton(ButtonId::StartGame, game.bitmaps.start,
                                      BUTTON_STARTGAME_X, BUTTON_STARTGAME_Y,
                                      BUTTON_STARTGAME_WIDTH, BUTTON_STARTGAME_HEIGHT, 460, 200));
    game.buttons.push_back(MakeButton(ButtonId::Help, game.bitmaps.help,
                                      BUTTON_HELP_X, BUTTON_HELP_Y,
                                      BUTTON_ICON_SIZE, BUTTON_ICON_SIZE, 70, 70));
    game.buttons.push_back(MakeButton(ButtonId::Settings, game.bitmaps.settings,
                                      BUTTON_HELP_X, BUTTON_HELP_Y - BUTTON_ICON_SIZE - 10,
                                      BUTTON_ICON_SIZE, BUTTON_ICON_SIZE, 70, 70));
    game.buttons.push_back(MakeButton(ButtonId::Save, game.bitmaps.save,
                                      BUTTON_HELP_X, BUTTON_HELP_Y - 2 * BUTTON_ICON_SIZE - 20,
                                      BUTTON_ICON_SIZE, BUTTON_ICON_SIZE, 70, 70));
}

void BuildGameScene(GameState& game)
{
    game.buttons.clear();
    game.ticks.clear();

    AddDirectionButton(game, ButtonId::Down, DIRECTION_BUTTON_X, DIRECTION_BUTTON_Y, ButtonDraw::Down);
    AddDirectionButton(game, ButtonId::Left, DIRECTION_BUTTON_X - DIRECTION_BUTTON_WIDTH - 5, DIRECTION_BUTTON_Y, ButtonDraw::Left);
    AddDirectionButton(game, ButtonId::Right, DIRECTION_BUTTON_X + DIRECTION_BUTTON_WIDTH + 5, DIRECTION_BUTTON_Y, ButtonDraw::Right);
    AddDirectionButton(game, ButtonId::Up, DIRECTION_BUTTON_X, DIRECTION_BUTTON_Y - DIRECTION_BUTTON_HEIGHT - 5, ButtonDraw::Up);
}

void BuildPauseScene(GameState& game)
{
    game.buttons.clear();
    game.ticks.clear();

    game.buttons.push_back(MakeButton(ButtonId::RestartGame, game.bitmaps.restart,
                                      BUTTON_STARTGAME_X, BUTTON_STARTGAME_Y + BUTTON_STARTGAME_HEIGHT / 2,
                                      BUTTON_STARTGAME_WIDTH, BUTTON_STARTGAME_HEIGHT, 460, 200));
    game.buttons.push_back(MakeButton(ButtonId::ContinueGame, game.bitmaps.continueIcon,
                                      BUTTON_STARTGAME_X, BUTTON_STARTGAME_Y - BUTTON_STARTGAME_HEIGHT / 2 - 40,
                                      BUTTON_STARTGAME_WIDTH, BUTTON_STARTGAME_HEIGHT, 460, 200));
    AddReturnButton(game);
}

void BuildOverScene(GameState& game)
{
    game.buttons.clear();
    game.ticks.clear();

    game.buttons.push_back(MakeButton(ButtonId::EndGame, game.bitmaps.gameOver,
                                      BUTTON_STARTGAME_X, BUTTON_STARTGAME_Y,
                                      BUTTON_STARTGAME_WIDTH, BUTTON_STARTGAME_HEIGHT, 460, 200));
    AddReturnButton(game);
}

void BuildHelpScene(GameState& game)
{
    game.buttons.clear();
    game.ticks.clear();
    AddReturnButton(game);
}

void BuildSettingsScene(GameState& game)
{
    game.buttons.clear();
    game.ticks.clear();

    AddReturnButton(game);

    const ButtonId plusIds[] = { ButtonId::BgmPlus, ButtonId::EffectPlus, ButtonId::SinglePointPlus,
                                 ButtonId::MagnifyPlus, ButtonId::SpeedPlus };
    const ButtonId minusIds[] = { ButtonId::BgmMinus, ButtonId::EffectMinus, ButtonId::SinglePointMinus,
                                  ButtonId::MagnifyMinus, ButtonId::SpeedMinus };
    for (int row = 0; row < 5; ++row)
    {
        const int y = STEADY_BUTTON_Y + row * STEP_ROW_HEIGHT;
        game.buttons.push_back(MakeButton(plusIds[row], nullptr, STEADY_BUTTON_X, y,
                                          STEADY_BUTTON_WIDTH, STEADY_BUTTON_HEIGHT,
                                          STEADY_BUTTON_WIDTH, STEADY_BUTTON_HEIGHT, ButtonDraw::Plus));
        game.buttons.push_back(MakeButton(minusIds[row], nullptr, STEADY_BUTTON_X + STEADY_BUTTON_WIDTH + 35, y,
                                          STEADY_BUTTON_WIDTH, STEADY_BUTTON_HEIGHT,
                                          STEADY_BUTTON_WIDTH, STEADY_BUTTON_HEIGHT, ButtonDraw::Minus));
    }

    game.ticks.push_back(MakeTick(TickId::BlindMode, game.bitmaps.tick, TICK_X, TICK_Y,
                                  TICK_WIDTH, TICK_HEIGHT, TICK_SOURCE_WIDTH, TICK_SOURCE_HEIGHT, game.blindMode));
    game.ticks.push_back(MakeTick(TickId::FoolMode, game.bitmaps.tick, TICK_X + 250, TICK_Y,
                                  TICK_WIDTH, TICK_HEIGHT, TICK_SOURCE_WIDTH, TICK_SOURCE_HEIGHT, game.foolMode));
}

void BuildSavingsScene(GameState& game)
{
    game.buttons.clear();
    game.ticks.clear();

    AddReturnButton(game);

    const ButtonId slotIds[] = { ButtonId::Savings1, ButtonId::Savings2, ButtonId::Savings3 };
    for (int slot = 0; slot < SAVE_SLOT_COUNT; ++slot)
    {
        const int y = SAVINGS_Y + (slot - 1) * (SAVINGS_HEIGHT + 15);
        game.buttons.push_back(MakeButton(slotIds[slot], game.bitmaps.saving, SAVINGS_X, y,
                                          SAVINGS_WIDTH, SAVINGS_HEIGHT, 230, 100));
    }
}

void SpawnPiece(GameState& game)
{
    if (game.previewSet != nullptr)
        game.brickSet = std::move(game.previewSet);
    else
        game.brickSet = std::make_unique<BrickSet>(
            CreateBrickSet(game.bitmaps.brick, 0, -3, RandomInt(7), RandomInt(4)));

    game.brickSet->cellX = RandomInt(7);
    game.brickSet->cellY = -3;
    ClampBrickSet(*game.brickSet);

    game.previewSet = std::make_unique<BrickSet>(
        CreateBrickSet(game.bitmaps.brick, PREVIEW_CELL_X, PREVIEW_CELL_Y, RandomInt(7), RandomInt(4)));
}

void BeginRun(GameState& game)
{
    game.brickSet.reset();
    game.previewSet.reset();
    game.gadget.reset();
    game.locked = false;
    SpawnPiece(game);

    game.clockStart = Clock::now();
    game.lastGravity = game.clockStart;
    game.clockRunning = true;
    game.runActive = true;

    EnterStage(game, game.foolMode ? StageId::GameFool : StageId::Game);
}

void StartRun(GameState& game)
{
    game.score = 0;
    game.timeUsed = 0.0;
    game.board.Clear();
    TouchBoard(game);

    BeginRun(game);
}

void ResumeRun(GameState& game)
{
    game.clockStart = Clock::now();
    game.lastGravity = game.clockStart;
    game.clockRunning = true;

    EnterStage(game, game.foolMode ? StageId::GameFool : StageId::Game);
}

void PauseRun(GameState& game)
{
    game.timeUsed = GameElapsedSeconds(game);
    game.clockRunning = false;

    SaveActiveSlot(game);
    EnterStage(game, StageId::Pause);
}

void EndRun(GameState& game)
{
    game.timeUsed = GameElapsedSeconds(game);
    game.clockRunning = false;
    game.runActive = false;

    game.brickSet.reset();
    game.previewSet.reset();
    game.gadget.reset();
    game.locked = false;
    game.board.Clear();
    TouchBoard(game);

    EnterStage(game, StageId::Over);
}

void LoadSlot(GameState& game, int slot)
{
    SaveData data;
    if (!LoadSave(slot, data))
        return;

    game.board.Clear();
    for (int row = 0; row < BOARD_ROWS; ++row)
        for (int column = 0; column < BOARD_COLUMNS; ++column)
            game.board.Set(row, column, data.cells[row][column]);
    TouchBoard(game);

    game.score = data.score;
    game.timeUsed = data.timeUsed;
    game.bgmVolume = data.bgmVolume;
    game.effectVolume = data.effectVolume;
    game.speed = data.speed;
    game.activeSlot = slot;

    AudioSetBgmVolume(game.bgmVolume);
    AudioSetEffectVolume(game.effectVolume);

    BeginRun(game);
}

void SaveActiveSlot(GameState& game)
{
    if (!game.runActive || game.activeSlot < 0)
        return;

    SaveData data;
    for (int row = 0; row < BOARD_ROWS; ++row)
        for (int column = 0; column < BOARD_COLUMNS; ++column)
            data.cells[row][column] = game.board.At(row, column);
    data.score = game.score;
    data.timeUsed = GameElapsedSeconds(game);
    data.bgmVolume = game.bgmVolume;
    data.effectVolume = game.effectVolume;
    data.speed = game.speed;

    WriteSave(game.activeSlot, data);
}

void ApplyGravity(GameState& game)
{
    const Clock::time_point now = Clock::now();
    if (now - game.lastGravity < std::chrono::milliseconds(game.speed * SPEED_MS_PER_UNIT))
        return;

    game.lastGravity = now;
    if (MoveBrickSetDown(game.board, *game.brickSet))
        game.locked = true;
}

void HardDrop(GameState& game)
{
    while (!MoveBrickSetDown(game.board, *game.brickSet))
    {
    }
    game.locked = true;
    AudioPlayEffect(Effect::Drop);
}

void HandleGadgetKeys(GameState& game)
{
    struct GadgetKey
    {
        bool* pressed;
        int id;
        int cost;
    };

    const GadgetKey keys[] = {
        { &game.input.gadgetRow, 0, GADGET_ROW_COST },
        { &game.input.gadgetColumn, 1, GADGET_COLUMN_COST },
        { &game.input.gadgetArea, 2, GADGET_AREA_COST },
    };

    for (const GadgetKey& key : keys)
    {
        if (!*key.pressed)
            continue;

        *key.pressed = false;
        if (game.gadget != nullptr || game.score < key.cost)
            continue;

        game.score -= key.cost;
        game.gadget = std::make_unique<Brick>(CreateBrick(game.bitmaps.gadget, key.id, RandomInt(10) + 1, -3));
    }
}

void HandlePlayKeys(GameState& game)
{
    InputState& input = game.input;

    if (input.up)
    {
        input.up = false;
        RotateBrickSet(game.board, *game.brickSet);
    }
    if (input.left)
    {
        input.left = false;
        MoveBrickSetLeft(game.board, *game.brickSet);
    }
    if (input.right)
    {
        input.right = false;
        MoveBrickSetRight(game.board, *game.brickSet);
    }

    if (input.space)
    {
        input.space = false;
        HardDrop(game);
        return;
    }

    if (input.down)
    {
        input.down = false;
        if (MoveBrickSetDown(game.board, *game.brickSet))
            game.locked = true;
    }

    if (game.foolMode)
        HandleGadgetKeys(game);
}

void TickGadget(GameState& game)
{
    if (game.locked)
    {
        const Brick& brick = *game.gadget;
        switch (brick.id)
        {
        case 0:
            game.board.DeleteRow(brick.cellY - 1);
            AudioPlayEffect(Effect::GadgetRow);
            break;
        case 1:
            game.board.DeleteColumn(brick.cellX - 1);
            AudioPlayEffect(Effect::GadgetColumn);
            break;
        case 2:
            game.board.ClearArea(brick.cellY - 3, brick.cellX - 3, brick.cellY + 1, brick.cellX + 1);
            AudioPlayEffect(Effect::GadgetArea);
            break;
        default:
            break;
        }

        TouchBoard(game);
        game.gadget.reset();
        game.locked = false;
        return;
    }

    InputState& input = game.input;

    if (input.left)
    {
        input.left = false;
        MoveBrickLeft(game.board, *game.gadget);
    }
    if (input.right)
    {
        input.right = false;
        MoveBrickRight(game.board, *game.gadget);
    }

    if (input.space)
    {
        input.space = false;
        while (!MoveBrickDown(game.board, *game.gadget))
        {
        }
        game.locked = true;
        return;
    }

    if (input.down)
    {
        input.down = false;
        if (MoveBrickDown(game.board, *game.gadget))
            game.locked = true;
    }

    const Clock::time_point now = Clock::now();
    if (now - game.lastGravity >= std::chrono::milliseconds(game.speed * SPEED_MS_PER_UNIT))
    {
        game.lastGravity = now;
        if (MoveBrickDown(game.board, *game.gadget))
            game.locked = true;
    }
}

void LockPiece(GameState& game)
{
    const BrickSet& set = *game.brickSet;
    game.score += LOCK_SCORE;

    for (int row = 0; row < 4; ++row)
        for (int column = 0; column < 4; ++column)
            if (set.shape[row][column])
                game.board.Set(set.cellY + row - 1, set.cellX + column - 1, set.shapeId + 1);

    const int cleared = game.board.ClearFullRows();
    if (cleared > 0)
    {
        game.score += game.singlePoint * Power(game.magnifyPoint, cleared - 1);
        AudioPlayEffect(Effect::Clear);
    }
    TouchBoard(game);

    // 方块顶到出生区就算本局结束，判断要在换上新方块之前完成
    const bool over = set.cellY <= 1;

    SpawnPiece(game);
    game.locked = false;

    if (over)
        EndRun(game);
}

void TickGame(GameState& game)
{
    // 暂停在任何进行中的状态下都要生效，包括道具正在下落时
    if (game.input.escape)
    {
        game.input.escape = false;
        PauseRun(game);
        return;
    }

    if (game.gadget != nullptr)
    {
        TickGadget(game);
        return;
    }

    if (game.locked)
    {
        LockPiece(game);
        return;
    }

    HandlePlayKeys(game);

    if (game.stage != StageId::Game && game.stage != StageId::GameFool)
        return;
    if (game.locked || game.gadget != nullptr || game.brickSet == nullptr)
        return;

    ApplyGravity(game);
}

void OnTickClick(GameState& game, Tick& tick)
{
    tick.state = !tick.state;
    switch (tick.id)
    {
    case TickId::BlindMode:
        game.blindMode = tick.state;
        break;
    case TickId::FoolMode:
        game.foolMode = tick.state;
        break;
    }
}

void OnButtonClick(GameState& game, Button& button)
{
    switch (button.id)
    {
    case ButtonId::StartGame:
    case ButtonId::RestartGame:
        StartRun(game);
        break;
    case ButtonId::ContinueGame:
        ResumeRun(game);
        break;
    case ButtonId::EndGame:
    case ButtonId::Return:
        EnterStage(game, StageId::Start);
        break;
    case ButtonId::Settings:
        EnterStage(game, StageId::Settings);
        break;
    case ButtonId::Help:
        EnterStage(game, StageId::Help);
        break;
    case ButtonId::Save:
        EnterStage(game, StageId::Savings);
        break;
    case ButtonId::BgmPlus:
        game.bgmVolume = std::min(game.bgmVolume + VOLUME_VAR, VOLUME_MAX);
        AudioSetBgmVolume(game.bgmVolume);
        break;
    case ButtonId::BgmMinus:
        game.bgmVolume = std::max(game.bgmVolume - VOLUME_VAR, 0);
        AudioSetBgmVolume(game.bgmVolume);
        break;
    case ButtonId::EffectPlus:
        game.effectVolume = std::min(game.effectVolume + VOLUME_VAR, VOLUME_MAX);
        AudioSetEffectVolume(game.effectVolume);
        break;
    case ButtonId::EffectMinus:
        game.effectVolume = std::max(game.effectVolume - VOLUME_VAR, 0);
        AudioSetEffectVolume(game.effectVolume);
        break;
    case ButtonId::SinglePointPlus:
        game.singlePoint = std::min(game.singlePoint + SINGLE_POINT_STEP, SINGLE_POINT_MAX);
        break;
    case ButtonId::SinglePointMinus:
        game.singlePoint = std::max(game.singlePoint - SINGLE_POINT_STEP, SINGLE_POINT_MIN);
        break;
    case ButtonId::MagnifyPlus:
        game.magnifyPoint = std::min(game.magnifyPoint + 1, MAGNIFY_MAX);
        break;
    case ButtonId::MagnifyMinus:
        game.magnifyPoint = std::max(game.magnifyPoint - 1, MAGNIFY_MIN);
        break;
    case ButtonId::SpeedPlus:
        game.speed = std::max(game.speed - 1, SPEED_MIN);
        break;
    case ButtonId::SpeedMinus:
        game.speed = std::min(game.speed + 1, SPEED_MAX);
        break;
    case ButtonId::Savings1:
        LoadSlot(game, 0);
        break;
    case ButtonId::Savings2:
        LoadSlot(game, 1);
        break;
    case ButtonId::Savings3:
        LoadSlot(game, 2);
        break;
    case ButtonId::Down:
        game.input.down = true;
        break;
    case ButtonId::Left:
        game.input.left = true;
        break;
    case ButtonId::Right:
        game.input.right = true;
        break;
    case ButtonId::Up:
        game.input.up = true;
        break;
    }
}

void OnButtonRightClick(GameState& game, const Button& button)
{
    switch (button.id)
    {
    case ButtonId::Savings1:
        ResetSave(0);
        break;
    case ButtonId::Savings2:
        ResetSave(1);
        break;
    case ButtonId::Savings3:
        ResetSave(2);
        break;
    case ButtonId::Down:
        game.input.space = true;
        break;
    default:
        break;
    }
}

void EnterStage(GameState& game, StageId stage)
{
    game.stage = stage;

    switch (stage)
    {
    case StageId::Start:
        AudioPlayBgm(Bgm::Init);
        BuildStartScene(game);
        break;
    case StageId::Game:
        AudioPlayBgm(Bgm::Proceed);
        BuildGameScene(game);
        break;
    case StageId::GameFool:
        AudioPlayBgm(Bgm::Fool);
        BuildGameScene(game);
        break;
    case StageId::Over:
        AudioStopBgm();
        BuildOverScene(game);
        break;
    case StageId::Pause:
        AudioStopBgm();
        BuildPauseScene(game);
        break;
    case StageId::Help:
        BuildHelpScene(game);
        break;
    case StageId::Settings:
        BuildSettingsScene(game);
        break;
    case StageId::Savings:
        BuildSavingsScene(game);
        break;
    }

    ClearInputEdges(game);
    InvalidateRect(game.hWnd, nullptr, FALSE);
}
}

double GameElapsedSeconds(const GameState& game)
{
    if (!game.clockRunning)
        return game.timeUsed;

    const std::chrono::duration<double> span = Clock::now() - game.clockStart;
    return game.timeUsed + span.count();
}

void GameInit(GameState& game, HWND hWnd)
{
    game.hWnd = hWnd;

    game.bitmaps.Load(GetModuleHandle(nullptr), hWnd);
    EnsureSaveDirectory();

    AudioInit();
    AudioSetBgmVolume(game.bgmVolume);
    AudioSetEffectVolume(game.effectVolume);

    EnterStage(game, StageId::Start);

    SetTimer(hWnd, TIMER_GAMETICK, TIMER_GAMETICK_ELAPSE, nullptr);
}

void GameShutdown(GameState& game)
{
    SaveActiveSlot(game);

    KillTimer(game.hWnd, TIMER_GAMETICK);
    AudioShutdown();

    game.bitmaps.Release();
    game.buttons.clear();
    game.ticks.clear();
    game.brickSet.reset();
    game.previewSet.reset();
    game.gadget.reset();
}

void GameOnKeyDown(GameState& game, WPARAM key)
{
    switch (key)
    {
    case 'W':
    case VK_UP:
        game.input.up = true;
        break;
    case 'S':
    case VK_DOWN:
        game.input.down = true;
        break;
    case 'A':
    case VK_LEFT:
        game.input.left = true;
        break;
    case 'D':
    case VK_RIGHT:
        game.input.right = true;
        break;
    case VK_ESCAPE:
        game.input.escape = true;
        break;
    case VK_SPACE:
        game.input.space = true;
        break;
    case 'J':
        game.input.gadgetRow = true;
        break;
    case 'K':
        game.input.gadgetColumn = true;
        break;
    case 'L':
        game.input.gadgetArea = true;
        break;
    case VK_F2:
        if (game.stage == StageId::Start)
            StartRun(game);
        break;
    default:
        break;
    }
}

void GameOnLButtonDown(GameState& game, LPARAM position)
{
    const int x = LOWORD(position);
    const int y = HIWORD(position);

    if (Button* button = HitTestButton(game.buttons, x, y))
        OnButtonClick(game, *button);
    else if (Tick* tick = HitTestTick(game.ticks, x, y))
        OnTickClick(game, *tick);

    // 界面上的数值与勾选状态可能已经改变，重绘一次
    InvalidateRect(game.hWnd, nullptr, FALSE);
}

void GameOnRButtonDown(GameState& game, LPARAM position)
{
    const int x = LOWORD(position);
    const int y = HIWORD(position);

    if (Button* button = HitTestButton(game.buttons, x, y))
        OnButtonRightClick(game, *button);

    InvalidateRect(game.hWnd, nullptr, FALSE);
}

void GameOnTimer(GameState& game)
{
    if (game.stage != StageId::Game && game.stage != StageId::GameFool)
        return;

    TickGame(game);
    InvalidateRect(game.hWnd, nullptr, FALSE);
}
