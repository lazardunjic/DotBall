#include "bestPlayers.h"
#include "ui_bestPlayers.h"
#include "QPainter"
#include <QJsonArray>
#include <QJsonObject>
#include <QFile>
#include <QJsonDocument>

BestPlayers::BestPlayers(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::BestPlayers)
{
    ui->setupUi(this);
    setWindowTitle("Best Players");

    ui->tableWidget_tabela->setColumnCount(3);
    ui->tableWidget_tabela->setHorizontalHeaderLabels(QStringList() << "Rank"<< "Username" << "Wins");


    connect(ui->button_back, &QPushButton::clicked, this, &BestPlayers::onBackButtonClicked);
    loadFromFile(QString("bestPlayers.json"));
    updateTable();
   // populateWithTestData();

}

BestPlayers::~BestPlayers()
{
    saveToFile(QString("bestPlayers.json"));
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
        m_players.erase(it); //proveriti

        m_players.insert(currentWins + 1, username);
    }
    else{
        m_players.insert(1, username);
    }
    updateTable();
}

void BestPlayers::updateTable()
{
    ui->tableWidget_tabela->setRowCount(0);

    auto it = m_players.end(); // proveriti
    int rowCount = 0;
    int rank=1;

    if(m_players.isEmpty()){
        return;
    }

    do{
        --it;
        ui->tableWidget_tabela->insertRow(rowCount);
        ui->tableWidget_tabela->setItem(rowCount, 0, new QTableWidgetItem(QString :: number(rank)));
         ui->tableWidget_tabela->setItem(rowCount, 1, new QTableWidgetItem(it.value()));
        ui->tableWidget_tabela->setItem(rowCount, 2, new QTableWidgetItem(QString :: number(it.key())));
        ui->tableWidget_tabela->resizeColumnsToContents();

        ++rank;

        std::cout << it.key() << " " <<it.value().toStdString() <<  std::endl;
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
void BestPlayers :: loadFromFile(const QString &filePath)
{
    QFile file(filePath);
    if(!file.exists()){
        qDebug() << "JSON FILE DOES NOT EXIST, STARTING WITH EMPTY FILE";
        return;
    }
    if(file.open(QIODevice ::ReadOnly)){
        QByteArray jsonData=file.readAll();
        file.close();

        QJsonDocument jsonDoc= QJsonDocument:: fromJson(jsonData);
        QJsonObject jsonObject=jsonDoc.object();

        m_players.clear();
        for(auto it=jsonObject.begin();it!=jsonObject.end();++it){

            m_players.insert(it.value().toInt(),it.key());
        }
    }else{
        qWarning() << "Could not open file";
    }
}
void BestPlayers :: saveToFile(const QString &filePath){
    QJsonObject jsonObject;
    for(auto it=m_players.begin();it!=m_players.end();++it){
        jsonObject.insert(it.value(),it.key());
    }
    QJsonDocument jsonDoc(jsonObject);
    QFile file(filePath);
    if(file.open(QIODevice:: WriteOnly)){
        file.write(jsonDoc.toJson());
        file.close();
    }
}
//test primer
void BestPlayers::populateWithTestData()
{

    addPlayer(Player(QString("Player5"),0,0));
    addPlayer(Player(QString("Player2"),0,0));
    addPlayer(Player(QString("Player5"),0,0));
    addPlayer(Player(QString("Player3"),0,0));
    updateTable();
}


