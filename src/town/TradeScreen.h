#ifndef TOWN_TRADESCREEN_H
#define TOWN_TRADESCREEN_H

#include <new>

#include "game/GameGlobals.h"
#include "game/GameTypes.h"
#include "ui/FxWidgetBase.h"

class FFont;
class FxButton;
class FxCheckBox;
class FxWidgetManager;
class SceneModel;
class TradeScreen;

// Who the player trades with (TradeScreen::m_mode, the "@TRADER" token's argument): a town's merchant, or the loot
// of a ship or a town, taken for nothing. The last two have their own plunder backdrops (a ship's, the ramparts');
// no caller passes them. text.ini [TRADER] heads the trader's column "Merchant", "Plunder!", "Overboard" and has no
// fourth value.
enum eTradeMode {
    TM_Merchant = 0,
    TM_Loot = 1,
    TM_Overboard = 2,
    TM_RampartsLoot = 3,
};

// The screen's click regions and keyboard rows (TradeScreen::m_row): a row per good (eGoodType, 1..6), the goods'
// icons, the buttons under the table. The widget buttons are indexed the same way where they share an id.
enum eTradeRow {
    TR_None = -1,
    TR_IconFirst = 12,  // + good - 1: a good's icon, the same row as the good
    TR_IconLast = 17,
    TR_SellAll = 18,
    TR_TakeAll = 19,
    TR_KeepPrize = 20,
    TR_SinkPrize = 21,
    TR_Exit = 22,       // the exit button (ui/MessageBox's DrawContinueButton)
};

// The widget buttons: an arrow per good that moves one unit to the player (buy, take), one that moves it to the
// trader (sell, drop), and the prize's two check boxes (only when a prize is offered).
const int TRADE_BUTTON_COUNT = 23;
const int TRADE_BUTTON_NONE = -1;
const int TRADE_BUTTON_BUY = 0;    // + good - GT_Food
const int TRADE_BUTTON_BUY_LAST = TRADE_BUTTON_BUY + GT_Cannons - GT_Food;
const int TRADE_BUTTON_SELL = TRADE_BUTTON_BUY_LAST + 1;   // + good - GT_Food
const int TRADE_BUTTON_SELL_LAST = TRADE_BUTTON_SELL + GT_Cannons - GT_Food;
const int TRADE_BUTTON_KEEP = TR_KeepPrize;
const int TRADE_BUTTON_SINK = TR_SinkPrize;

// TradeScreen::m_prizeShip without a prize.
const int TRADE_NO_PRIZE = -1;

// TradeScreen::m_fonts: s_tradeFontFiles.
enum eTradeFont {
    TRADE_FONT_TABLE = 0,    // capt kidd 30pt: Take All!, Sell All!
    TRADE_FONT_HEADING = 1,  // capt kidd 48pt: the columns' names
    TRADE_FONT_HAND = 2,     // loaded, not drawn with
    TRADE_FONT_COUNT = 3,
};

// TradeScreen::m_labelWidths: the labels whose highlight bars take their widths.
enum eTradeLabel {
    TRADE_LABEL_SELL_ALL = 0,
    TRADE_LABEL_KEEP = 1,
    TRADE_LABEL_SINK = 2,
    TRADE_LABEL_COUNT = 3,
};

// Reports the screen's buttons' events to it: the button clicked or under the mouse.
class TradeScreenListener : public FxWidgetListener {
public:
    explicit TradeScreenListener(TradeScreen* screen) : m_screen(screen), m_activeButton(TRADE_BUTTON_NONE) {
    }
    virtual bool OnEvent(FxWidget* widget, int event, int arg1, int arg2);

    TradeScreen* m_screen;
    // Clicked or entered, TRADE_BUTTON_NONE when the mouse left it; held down, a buy / sell button repeats.
    int m_activeButton;
};

// The trade screen: the merchant's goods and prices against the player's cargo, or a prize's loot. Constructing it
// runs it: stock and prices are copied in, traded, and copied back when the player leaves; deleting it takes the
// screen down (and gives up the prize ship when the player sank her).
class TradeScreen {
public:
    // prizeOffered: a captured ship (prizeShip, the last of the fleet) can be kept or sunk.
    TradeScreen(bool prizeOffered, int cityIndex, int mode, int* stock, int* prices, int prizeShip);
    ~TradeScreen();

    // The scene behind the table, the widgets and fonts.
    void Open();
    void Close();
    void LoadFonts();
    // The loop, until the player leaves.
    void Run();
    // One frame of the table, its click regions, and the plunder and prize panels.
    void Draw();

    // The trader's side of the deal: the trader can pay for the good and the player has it.
    bool CanSell(int good) const {
        return m_stock[GT_Gold] >= m_prices[good] && g_player.stock[good] > 0 && good >= GT_Food &&
               good <= GT_Cannons;
    }
    // The player can pay for a unit of the good, the trader has it and the fleet has room.
    bool CanBuy(int good) const;
    // One unit of the good to the trader, or to the player; feedback: the click and error sounds, and the repeat
    // timer (keys held down feed back every 50 ms only).
    void Sell(bool feedback, int good);
    void Buy(bool feedback, int good);
    // Keeps or sinks the prize: the check boxes follow; sinking dumps the cargo that no longer fits.
    void SetKeepPrize(bool keep, bool playSound);
    // The keyboard's down / up through the rows.
    void NextRow();
    void PreviousRow();
    // What the trader pays for the player's trade goods (not food or cannons), at most its gold.
    int GetSellAllValue() const;
    // The trader's stock of the six goods.
    int GetStockTotal() const {
        return m_stock[GT_Food] + m_stock[GT_Luxuries] + m_stock[GT_Goods] + m_stock[GT_Spice] + m_stock[GT_Sugar] +
               m_stock[GT_Cannons];
    }
    bool CanTakeAll() const;
    // Whether keeping the prize leaves the fleet too few hands to sail at full speed.
    bool IsFleetSpeedReduced() const;
    // Gives the trader cargo, one unit at a time, until the fleet's holds suffice.
    void DumpCargoToFit();

    int m_mode;               // eTradeMode
    int m_merchantAnimation;  // eLeaderSceneRequest: the merchant's next animation, after a buy or a sale
    int m_cityIndex;
    bool m_done;
    int m_stock[GOOD_TYPE_COUNT];   // the trader's; [GT_Gold] its gold (a loot's gold, counted onto the screen)
    int m_prices[GOOD_TYPE_COUNT];  // [GT_Gold] 0 for loot: its gold goes to the player at once
    int m_row;                // eTradeRow under the mouse or the keyboard's
    int m_lastRepeatTime;     // g_currentScaledInputLogTimeMs of the last buy / sell
    int m_repeatDelay;        // ms; a held button repeats faster, down to 50
    int m_prizeShip;          // TRADE_NO_PRIZE for none
    bool m_keepPrize;
    bool m_prizeOffered;
    FxWidgetManager* m_widgets;
    TradeScreenListener* m_listener;
    FxWidgetPtr m_buttons[TRADE_BUTTON_COUNT];
    FFont* m_fonts[TRADE_FONT_COUNT];
    SceneModel* m_prizeModel;
    int m_takeAllWidth;       // the labels' widths as last drawn: their highlight bars
    int m_labelWidths[TRADE_LABEL_COUNT];
    int m_shownGold;          // the loot's gold counted so far
    bool m_bCoinsDone;        // the coins' sound stopped and the last coin played
};

// The button of the screen's widgets at (x, y) in the interface's 640 x 480 units (scaled to 1024 x 768) and z.
FxButton* CreateTradeButton(const char* name, const char* model, int x, int y, int z);
FxCheckBox* CreateTradeCheckBox(const char* name, const char* model, int x, int y, int z);
// The row of a buy or sell button (eGoodType), TR_None for the others.
int GetTradeButtonGood(int button);

#endif
