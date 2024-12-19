#include "bestPlayers.h"
#include "ui_bestPlayers.h"
#include "QPainter"

BestPlayers::BestPlayers(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::BestPlayers)
{
    ui->setupUi(this);
    setWindowTitle("Best Players");

    connect(ui->button_back, &QPushButton::clicked, this, &BestPlayers::onBackButtonClicked);
}

BestPlayers::~BestPlayers()
{
    delete ui;
}

void BestPlayers::addPlayer(const Player &player)
{
    auto username = player.username();
    bool playerExists = false;
    auto it = m_players.begin();
    while(it != m_players.end()){
        if(it.value() == username){
            playerExists = true;
            break;
        }
        ++it;
    }

    if(playerExists){
        auto currentWins = it.key();
        m_players.erase(it);

        m_players.insert(currentWins + 1, username);
    }
    else{
        m_players.insert(0, username);
    }
    updateTable();
}

void BestPlayers::updateTable()
{
    ui->tableWidget_tabela->setRowCount(0);

    auto it = m_players.end(); // proveriti
    int rowCount = 0;

    do{
        --it;
        ui->tableWidget_tabela->insertRow(rowCount);
        ui->tableWidget_tabela->setItem(rowCount, 0, new QTableWidgetItem(it.key()));
        ui->tableWidget_tabela->setItem(rowCount, 0, new QTableWidgetItem(it.value()));

        std::cout << it.key() << std::endl;
        ++rowCount;
    }while(it != m_players.begin() && rowCount < 10);

}


void BestPlayers::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    QPixmap background(":/images/lobby1.png");
    painter.drawPixmap(this->rect(), background.scaled(this->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
}

void BestPlayers::onBackButtonClicked()
{
    close();
}

