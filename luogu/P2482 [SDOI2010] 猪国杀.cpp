#include <bits/stdc++.h>
using namespace std;

enum class Intent { XIAN_YIN_QIN, BIAO_DI_YI };

enum class Card {
    TAO,
    SHA,
    SHAN,
    JUE_DOU,
    NAN_ZHU_RU_QIN,
    WAN_JIAN_QI_FA,
    WU_XIE_KE_JI,
    ZHU_GE_LIAN_NU
};

istream& operator>>(istream& in, Card& card);
ostream& operator<<(ostream& out, Card card);

class Deck {
   private:
    int idx;
    vector<Card> cards;

   public:
    Deck(const vector<Card>& cards);

    Card drawACard();
};

enum class Role { UNKNOWN, ZHU_ZHU, ZHONG_ZHU, FAN_ZHU, LEI_FAN_ZHU };

istream& operator>>(istream& in, Role& role);
ostream& operator<<(ostream& out, Role role);

class Player;

class Action {
   private:
    optional<Card> card;
    vector<Player*> targets;

    static const Action noAction;

    Action(const optional<Card>& card, const vector<Player*>& targets);

   public:
    static const Action& empty();
    static Action playACard(Card card, Player* target);
    static Action playAnAOE(Card card, const vector<Player*>& targets);

    bool isPlay() const;
    bool play(Card card) const;
    Player* getTarget() const;
    const vector<Player*>& getTargets() const;
};

class Player {
   protected:
    const int idx;
    const Role innerRole;
    int hp;
    bool hasZhuGeLianNu;
    bool hasPlayedShaThisTurn;
    list<Card> hand;
    Role outerRole;

    static const int maxHp = 4;

    Player(int idx, Role innerRole, const vector<Card>& hand,
           Role outerRole = Role::UNKNOWN);

    bool canPlaySha() const;
    bool hasCardInHand(Card card) const;
    void removeCardFromHand(Card card);
    void useTao();
    void useSha();
    void useJueDou();
    void equipZhuGeLianNu();

    void revealRole();

   public:
    int getIdx() const;
    bool is(Role role) const;
    bool isLike(Role role) const;
    bool isAlive() const;
    virtual bool shouldBeFriendlyTo(const Player* target) const = 0;
    virtual bool shouldBeHostileTo(const Player* target) const = 0;
    virtual Player* chooseJueDouTarget(const vector<Player*>& targets) const;

    void resetTurnState();
    void drawCards(Deck& deck, int number);
    Action takeAction(const vector<Player*>& targets);
    Action tryPlayCard(Card card, Player* target);
    virtual Action respondToJueDou(Player* source);
    Action respondToWuXieKeJi(Player* target, Intent intent);
    void trySaveSelf();
    virtual void onDamaged(Player* source, Card card);
    virtual void onKill(const Player* target, Deck& deck);

    void decreaseHp();
    void markAsLeiFanZhu();
    void outputHand() const;

    virtual ~Player() = default;
};

class ZhuZhu : public Player {
   public:
    ZhuZhu(int idx, const vector<Card>& hand);

    bool shouldBeFriendlyTo(const Player* target) const;
    bool shouldBeHostileTo(const Player* target) const;

    void onDamaged(Player* source, Card card);
    void onKill(const Player* target, Deck& deck);
    void discardAllCards();
};

class ZhongZhu : public Player {
   public:
    ZhongZhu(int idx, const vector<Card>& hand);

    bool shouldBeFriendlyTo(const Player* target) const;
    bool shouldBeHostileTo(const Player* target) const;

    Action respondToJueDou(Player* source);
};

class FanZhu : public Player {
   public:
    FanZhu(int idx, const vector<Card>& hand);

    bool shouldBeFriendlyTo(const Player* target) const;
    bool shouldBeHostileTo(const Player* target) const;
    Player* chooseJueDouTarget(const vector<Player*>& targets) const;
};

class PlayerFactory {
   public:
    static unique_ptr<Player> createPlayer(int idx, Role role,
                                           const vector<Card>& hand);
};

class ZhuGuoSha {
   private:
    vector<unique_ptr<Player>> players;
    Deck deck;
    Role winner;

    void runPlayPhase(Player* player);
    bool playCard(Player* player);
    vector<Player*> alivePlayersAfter(const Player* player, bool includeSelf);
    void resolveSha(Player* source, Player* target);
    void resolveJueDou(Player* source, Player* target);
    void resolveAOE(Player* source, const vector<Player*>& targets,
                    Card sourceCard, Card respondCard);
    bool resolveWuXieKeJi(const Player* source, Player* target, Intent intent);
    void dealDamage(Player* source, Player* target, Card card);
    Role determineWinner();

   public:
    static const int ZHU_ZHU_IDX = 0;

    ZhuGuoSha(int n, const vector<Role>& roles,
              const vector<vector<Card>>& hands, const vector<Card>& deck);

    void run();
    void printFinalState();
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int initHandNumber = 4;
    int n, m;
    cin >> n >> m;
    vector<Role> roles(n);
    vector<vector<Card>> hands(n, vector<Card>(initHandNumber));
    for (int i = 0; i < n; ++i) {
        cin >> roles[i];
        for (int j = 0; j < initHandNumber; ++j) {
            cin >> hands[i][j];
        }
    }
    vector<Card> deck(m);
    for (int i = 0; i < m; ++i) {
        cin >> deck[i];
    }

    ZhuGuoSha game(n, roles, hands, deck);
    game.run();
    game.printFinalState();

    return 0;
}

/* enum class Card */

istream& operator>>(istream& in, Card& card) {
    char ch;
    in >> ch;
    switch (ch) {
        case 'P':
            card = Card::TAO;
            break;
        case 'K':
            card = Card::SHA;
            break;
        case 'D':
            card = Card::SHAN;
            break;
        case 'F':
            card = Card::JUE_DOU;
            break;
        case 'N':
            card = Card::NAN_ZHU_RU_QIN;
            break;
        case 'W':
            card = Card::WAN_JIAN_QI_FA;
            break;
        case 'J':
            card = Card::WU_XIE_KE_JI;
            break;
        case 'Z':
            card = Card::ZHU_GE_LIAN_NU;
            break;
        default:
            in.setstate(ios::failbit);
    }
    return in;
}

ostream& operator<<(ostream& out, Card card) {
    switch (card) {
        case Card::TAO:
            out << 'P';
            break;
        case Card::SHA:
            out << 'K';
            break;
        case Card::SHAN:
            out << 'D';
            break;
        case Card::JUE_DOU:
            out << 'F';
            break;
        case Card::NAN_ZHU_RU_QIN:
            out << 'N';
            break;
        case Card::WAN_JIAN_QI_FA:
            out << 'W';
            break;
        case Card::WU_XIE_KE_JI:
            out << 'J';
            break;
        case Card::ZHU_GE_LIAN_NU:
            out << 'Z';
            break;
    }
    return out;
}

/* class Deck */

Deck::Deck(const vector<Card>& cards) : idx(0), cards(cards) {
    assert(!cards.empty());
}

Card Deck::drawACard() {
    idx = min(idx, (int)cards.size() - 1);
    return cards[idx++];
}

/* enum class Role */

istream& operator>>(istream& in, Role& role) {
    string str;
    in >> str;
    if (str == "MP") {
        role = Role::ZHU_ZHU;
    } else if (str == "ZP") {
        role = Role::ZHONG_ZHU;
    } else if (str == "FP") {
        role = Role::FAN_ZHU;
    } else {
        in.setstate(ios::failbit);
    }
    return in;
}

ostream& operator<<(ostream& out, Role role) {
    switch (role) {
        case Role::UNKNOWN:
            out << "UP";
            break;
        case Role::ZHU_ZHU:
            out << "MP";
            break;
        case Role::ZHONG_ZHU:
            out << "ZP";
            break;
        case Role::FAN_ZHU:
            out << "FP";
            break;
        case Role::LEI_FAN_ZHU:
            out << "LFP";
            break;
    }
    return out;
}

/* class Action */

const Action Action::noAction(nullopt, vector<Player*>());

Action::Action(const optional<Card>& card, const vector<Player*>& targets)
    : card(card), targets(targets) {}

const Action& Action::empty() { return noAction; }

Action Action::playACard(Card card, Player* target) {
    return Action(card, vector<Player*>{target});
}

Action Action::playAnAOE(Card card, const vector<Player*>& targets) {
    return Action(card, targets);
}

bool Action::isPlay() const { return card.has_value(); }

bool Action::play(Card card) const {
    return (this->card).has_value() && (this->card).value() == card;
}

Player* Action::getTarget() const {
    assert(!targets.empty());
    return targets[0];
}

const vector<Player*>& Action::getTargets() const { return targets; }

/* class Player */

Player::Player(int idx, Role innerRole, const vector<Card>& hand,
               Role outerRole)
    : idx(idx),
      innerRole(innerRole),
      hp(maxHp),
      hasZhuGeLianNu(false),
      hand(hand.begin(), hand.end()),
      outerRole(outerRole) {}

bool Player::canPlaySha() const {
    return hasZhuGeLianNu || !hasPlayedShaThisTurn;
}

bool Player::hasCardInHand(Card card) const {
    for (Card cardInHand : hand) {
        if (cardInHand == card) {
            return true;
        }
    }
    return false;
}

void Player::removeCardFromHand(Card card) {
    for (list<Card>::iterator it = hand.begin(); it != hand.end(); ++it) {
        if (*it == card) {
            hand.erase(it);
            return;
        }
    }
}

void Player::useTao() {
    removeCardFromHand(Card::TAO);
    ++hp;
}

void Player::useSha() {
    removeCardFromHand(Card::SHA);
    revealRole();
    hasPlayedShaThisTurn = true;
}

void Player::useJueDou() {
    removeCardFromHand(Card::JUE_DOU);
    revealRole();
}

void Player::equipZhuGeLianNu() {
    removeCardFromHand(Card::ZHU_GE_LIAN_NU);
    hasZhuGeLianNu = true;
}

void Player::revealRole() { outerRole = innerRole; }

int Player::getIdx() const { return idx; }

bool Player::is(Role role) const { return innerRole == role; }

bool Player::isLike(Role role) const { return outerRole == role; }

bool Player::isAlive() const { return hp > 0; }

Player* Player::chooseJueDouTarget(const vector<Player*>& targets) const {
    for (Player* target : targets) {
        if (shouldBeHostileTo(target)) {
            return target;
        }
    }
    return nullptr;
}

void Player::resetTurnState() { hasPlayedShaThisTurn = false; }

void Player::drawCards(Deck& deck, int number) {
    for (int i = 0; i < number; ++i) {
        hand.emplace_back(deck.drawACard());
    }
}

Action Player::takeAction(const vector<Player*>& targets) {
    assert(!targets.empty());
    Player* nextTarget = targets[0];
    for (Card card : hand) {
        if (card == Card::TAO && hp < maxHp) {
            useTao();
            return Action::playACard(Card::TAO, this);
        }
        if (card == Card::SHA && canPlaySha() &&
            shouldBeHostileTo(nextTarget)) {
            useSha();
            return Action::playACard(Card::SHA, nextTarget);
        }
        if (card == Card::JUE_DOU) {
            Player* target = chooseJueDouTarget(targets);
            if (target != nullptr) {
                useJueDou();
                return Action::playACard(Card::JUE_DOU, target);
            }
        }
        if (card == Card::NAN_ZHU_RU_QIN || card == Card::WAN_JIAN_QI_FA) {
            removeCardFromHand(card);
            return Action::playAnAOE(card, targets);
        }
        if (card == Card::ZHU_GE_LIAN_NU) {
            equipZhuGeLianNu();
            return Action::playACard(Card::ZHU_GE_LIAN_NU, this);
        }
    }
    return Action::empty();
}

Action Player::tryPlayCard(Card card, Player* target) {
    if (hasCardInHand(card)) {
        removeCardFromHand(card);
        return Action::playACard(card, target);
    }
    return Action::empty();
}

Action Player::respondToJueDou(Player* source) {
    return tryPlayCard(Card::SHA, source);
}

Action Player::respondToWuXieKeJi(Player* target, Intent intent) {
    bool shouldPlayWuXieKeJi = false;
    if (intent == Intent::XIAN_YIN_QIN && shouldBeFriendlyTo(target)) {
        shouldPlayWuXieKeJi = true;
    }
    if (intent == Intent::BIAO_DI_YI && shouldBeHostileTo(target)) {
        shouldPlayWuXieKeJi = true;
    }
    if (!shouldPlayWuXieKeJi) {
        return Action::empty();
    }
    const Action& action = tryPlayCard(Card::WU_XIE_KE_JI, target);
    if (action.isPlay()) {
        revealRole();
    }
    return action;
}

void Player::trySaveSelf() {
    if (hasCardInHand(Card::TAO)) {
        useTao();
    }
}

void Player::onDamaged(Player*, Card) {}

void Player::onKill(const Player* target, Deck& deck) {
    if (target->is(Role::FAN_ZHU)) {
        drawCards(deck, 3);
    }
}

void Player::decreaseHp() { --hp; }

void Player::markAsLeiFanZhu() {
    if (outerRole == Role::UNKNOWN) {
        outerRole = Role::LEI_FAN_ZHU;
    }
}

void Player::outputHand() const {
    for (list<Card>::const_iterator it = hand.begin(); it != hand.end(); ++it) {
        if (it != hand.begin()) {
            cout << ' ';
        }
        cout << *it;
    }
}

/* class ZhuZhu */

ZhuZhu::ZhuZhu(int idx, const vector<Card>& hand)
    : Player(idx, Role::ZHU_ZHU, hand, Role::ZHU_ZHU) {}

bool ZhuZhu::shouldBeFriendlyTo(const Player* target) const {
    return target->isLike(Role::ZHU_ZHU) || target->isLike(Role::ZHONG_ZHU);
}

bool ZhuZhu::shouldBeHostileTo(const Player* target) const {
    return target->isLike(Role::FAN_ZHU) || target->isLike(Role::LEI_FAN_ZHU);
}

void ZhuZhu::onDamaged(Player* source, Card card) {
    if (card == Card::NAN_ZHU_RU_QIN || card == Card::WAN_JIAN_QI_FA) {
        source->markAsLeiFanZhu();
    }
}

void ZhuZhu::onKill(const Player* target, Deck& deck) {
    Player::onKill(target, deck);
    if (target->is(Role::ZHONG_ZHU)) {
        discardAllCards();
    }
}

void ZhuZhu::discardAllCards() {
    hasZhuGeLianNu = false;
    hand.clear();
}

/* class ZhongZhu */

ZhongZhu::ZhongZhu(int idx, const vector<Card>& hand)
    : Player(idx, Role::ZHONG_ZHU, hand) {}

bool ZhongZhu::shouldBeFriendlyTo(const Player* target) const {
    return target->isLike(Role::ZHU_ZHU) || target->isLike(Role::ZHONG_ZHU);
}

bool ZhongZhu::shouldBeHostileTo(const Player* target) const {
    return target->isLike(Role::FAN_ZHU);
}

Action ZhongZhu::respondToJueDou(Player* source) {
    if (source->isLike(Role::ZHU_ZHU)) {
        return Action::empty();
    }
    return Player::respondToJueDou(source);
}

/* class FanZhu */

FanZhu::FanZhu(int idx, const vector<Card>& hand)
    : Player(idx, Role::FAN_ZHU, hand) {}

bool FanZhu::shouldBeFriendlyTo(const Player* target) const {
    return target->isLike(Role::FAN_ZHU);
}

bool FanZhu::shouldBeHostileTo(const Player* target) const {
    return target->isLike(Role::ZHU_ZHU) || target->isLike(Role::ZHONG_ZHU);
}

Player* FanZhu::chooseJueDouTarget(const vector<Player*>& targets) const {
    for (Player* target : targets) {
        if (target->isLike(Role::ZHU_ZHU)) {
            return target;
        }
    }
    return nullptr;
}

/* class PlayerFactory */

unique_ptr<Player> PlayerFactory::createPlayer(int idx, Role role,
                                               const vector<Card>& hand) {
    if (role == Role::ZHU_ZHU) {
        return make_unique<ZhuZhu>(idx, hand);
    }
    if (role == Role::ZHONG_ZHU) {
        return make_unique<ZhongZhu>(idx, hand);
    }
    if (role == Role::FAN_ZHU) {
        return make_unique<FanZhu>(idx, hand);
    }
    // 不可能走到这里
    return nullptr;
}

/* ZhuGuoSha */

void ZhuGuoSha::runPlayPhase(Player* player) {
    player->resetTurnState();
    player->drawCards(deck, 2);
    while (winner == Role::UNKNOWN && player->isAlive()) {
        if (!playCard(player)) {
            break;
        }
    }
}

bool ZhuGuoSha::playCard(Player* player) {
    const Action& action = player->takeAction(alivePlayersAfter(player, false));
    if (!action.isPlay()) {
        return false;
    }
    if (action.play(Card::SHA)) {
        resolveSha(player, action.getTarget());
        return true;
    }
    if (action.play(Card::JUE_DOU)) {
        resolveJueDou(player, action.getTarget());
        return true;
    }
    if (action.play(Card::NAN_ZHU_RU_QIN)) {
        resolveAOE(player, action.getTargets(), Card::NAN_ZHU_RU_QIN,
                   Card::SHA);
    }
    if (action.play(Card::WAN_JIAN_QI_FA)) {
        resolveAOE(player, action.getTargets(), Card::WAN_JIAN_QI_FA,
                   Card::SHAN);
    }
    return true;
}

vector<Player*> ZhuGuoSha::alivePlayersAfter(const Player* player,
                                             bool includeSelf) {
    vector<Player*> otherAlivePlayers;
    for (int i = (includeSelf ? 0 : 1); i < (int)players.size(); ++i) {
        Player* other = players[(player->getIdx() + i) % players.size()].get();
        if (!other->isAlive()) {
            continue;
        }
        otherAlivePlayers.emplace_back(other);
    }
    return otherAlivePlayers;
}

void ZhuGuoSha::resolveSha(Player* source, Player* target) {
    const Action& action = target->tryPlayCard(Card::SHAN, source);
    if (action.isPlay()) {
        return;
    }
    dealDamage(source, target, Card::SHA);
}

void ZhuGuoSha::resolveJueDou(Player* source, Player* target) {
    if (resolveWuXieKeJi(source, target, Intent::XIAN_YIN_QIN)) {
        return;
    }
    Player* winner = nullptr;
    Player* loser = nullptr;
    while (true) {
        const Action& targetAction = target->respondToJueDou(source);
        if (!targetAction.isPlay()) {
            winner = source;
            loser = target;
            break;
        }
        const Action& sourceAction = source->respondToJueDou(target);
        if (!sourceAction.isPlay()) {
            winner = target;
            loser = source;
            break;
        }
    }
    dealDamage(winner, loser, Card::JUE_DOU);
}

void ZhuGuoSha::resolveAOE(Player* source, const vector<Player*>& targets,
                           Card sourceCard, Card respondCard) {
    for (Player* target : targets) {
        if (resolveWuXieKeJi(source, target, Intent::XIAN_YIN_QIN)) {
            continue;
        }
        const Action& action = target->tryPlayCard(respondCard, source);
        if (action.isPlay()) {
            continue;
        }
        dealDamage(source, target, sourceCard);
        if (winner != Role::UNKNOWN) {
            return;
        }
    }
}

bool ZhuGuoSha::resolveWuXieKeJi(const Player* source, Player* target,
                                 Intent intent) {
    Player* wuXiePlayer = nullptr;
    const vector<Player*> players = alivePlayersAfter(source, true);
    for (Player* player : players) {
        const Action& action = player->respondToWuXieKeJi(target, intent);
        if (action.isPlay()) {
            wuXiePlayer = player;
            break;
        }
    }
    if (wuXiePlayer == nullptr) {
        return false;
    }
    return !resolveWuXieKeJi(wuXiePlayer, target,
                             intent == Intent::XIAN_YIN_QIN
                                 ? Intent::BIAO_DI_YI
                                 : Intent::XIAN_YIN_QIN);
}

void ZhuGuoSha::dealDamage(Player* source, Player* target, Card card) {
    target->decreaseHp();
    target->onDamaged(source, card);
    if (target->isAlive()) {
        return;
    }
    target->trySaveSelf();
    if (target->isAlive()) {
        return;
    }
    if (determineWinner() != Role::UNKNOWN) {
        return;
    }
    source->onKill(target, deck);
}

Role ZhuGuoSha::determineWinner() {
    if (!players[ZHU_ZHU_IDX]->isAlive()) {
        return winner = Role::FAN_ZHU;
    }

    bool allFanZhuIsDead = true;
    for (const unique_ptr<Player>& player : players) {
        if (player->is(Role::FAN_ZHU) && player->isAlive()) {
            allFanZhuIsDead = false;
            break;
        }
    }
    if (allFanZhuIsDead) {
        return winner = Role::ZHU_ZHU;
    }
    return winner = Role::UNKNOWN;
}

ZhuGuoSha::ZhuGuoSha(int n, const vector<Role>& roles,
                     const vector<vector<Card>>& hands,
                     const vector<Card>& deck)
    : deck(deck), winner(Role::UNKNOWN) {
    for (int i = 0; i < n; ++i) {
        players.emplace_back(
            PlayerFactory::createPlayer(i, roles[i], hands[i]));
    }
}

void ZhuGuoSha::run() {
    determineWinner();
    int playerIdx = 0;
    while (winner == Role::UNKNOWN) {
        Player* player = players[playerIdx].get();
        playerIdx = (playerIdx + 1) % players.size();
        if (!player->isAlive()) {
            continue;
        }
        runPlayPhase(player);
    }
}

void ZhuGuoSha::printFinalState() {
    cout << winner << '\n';
    for (const unique_ptr<Player>& player : players) {
        if (!player->isAlive()) {
            cout << "DEAD" << '\n';
            continue;
        }
        player->outputHand();
        cout << '\n';
    }
}
