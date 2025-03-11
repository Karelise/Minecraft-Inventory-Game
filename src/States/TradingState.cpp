#include "TradingState.h"

TradingState::TradingState(Player* player, ItemHandler* instantiator): State(player){
    this->instantiator = instantiator;
    this->background.load("images/states/villagerState.png");
    this-> paymentContainer1 = ItemContainer(140,210); // Must Change
    this-> paymentContainer2 = ItemContainer(245,210); // Must Change
    this-> itemForSaleContainer = ItemContainer(485,215); //Must Change
    //vector<int> tradableItems;
    ofImage paymentItem;
    ofImage availableTradeItem;

}

bool TradingState:: canTrade(){return true;}
void TradingState::trade(){}

void TradingState::update(){ if (canTrade()) trade(); }

void TradingState::mouseMoved(int x, int y){
    State::mouseMoved(x,y);
    //checks if the mouse entered the trading slots
    this->paymentContainer1.mouseEntered(x,y);
    this->paymentContainer2.mouseEntered(x,y);
    this->itemForSaleContainer.mouseEntered(x,y);
}
void TradingState::mousePressed(int x, int y, int button){
    State::mousePressed(x,y,button);
    //checks if player clicked on trading slots
    if (button == 0) {
        this->paymentContainer1.leftMouseClicked(x,y,this->getPlayer()->getCursorContainer());
        this->paymentContainer2.leftMouseClicked(x,y,this->getPlayer()->getCursorContainer());
        // Only allow interaction if the player's container is empty
        if (this->getPlayer()->getCursorContainer().isEmpty())this->itemForSaleContainer.leftMouseClicked(x,y,this->getPlayer()->getCursorContainer());
    }
     if (button == 2) {
        this->paymentContainer1.rightMouseClicked(x,y,this->getPlayer()->getCursorContainer());
        this->paymentContainer2.rightMouseClicked(x,y,this->getPlayer()->getCursorContainer());
        // Only allow interaction with the the player's container is empty
        if (this->getPlayer()->getCursorContainer().isEmpty()){
            this->itemForSaleContainer.rightMouseClicked(x,y,this->getPlayer()->getCursorContainer()); 
        }
    }
    
}
void TradingState::draw(){
    this->trade();
    this->background.draw(0,0);
    this->paymentContainer1.draw();
    this->paymentContainer2.draw();
    this->itemForSaleContainer.draw();
    this->getPlayer()->draw();
}