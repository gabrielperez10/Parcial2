#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->calc1_bttn->setEnabled(false);
    ui->calc2_bttn->setEnabled(false);

    ui->input_time->setEnabled(false);
    ui->x_label->setEnabled(false);
    ui->y_label->setEnabled(false);
    ui->bat_label->setEnabled(false);

    ui->input_t_min->setEnabled(false);
    ui->input_t_max->setEnabled(false);
    ui->energy_label->setEnabled(false);

    connect(ui->plot_bttn, SIGNAL(clicked(bool)), this, SLOT(plot()));
    connect(ui->calc2_bttn, SIGNAL(clicked(bool)), this, SLOT(integrate()));
    connect(ui->calc1_bttn, SIGNAL(clicked(bool)), this, SLOT(evaluate()));

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::plot(){
    FILE *f = fopen("C:/Users/lylu_/OneDrive/Escritorio/qt/parcial2/build/Desktop_Qt_6_8_2_MinGW_64_bit-Debug/debug/registro_dron.dat", "rb");
    if(f == NULL){
        qDebug() << "Sonamos!";
        return;
    }

    fseek(f,0,SEEK_END);
    int cant_elem = ftell(f)/4;
    N = cant_elem/4;
    fseek(f,0,SEEK_SET);

    for(int i=0; i<N; i++){
        float aux_x;
        float aux_y;
        float aux_t;
        float aux_b;

        if(fread(&aux_x,sizeof(float),1,f)!=0){
            x.append((double)aux_x);
        }
        if(fread(&aux_y,sizeof(float),1,f)!=0){
            y.append((double)aux_y);
        }
        if(fread(&aux_t,sizeof(float),1,f)!=0){
            t.append((double)aux_t);
        }
        if(fread(&aux_b,sizeof(float),1,f)!=0){
            b.append((double)aux_b);
        }
    }

    if(ui->x_graph->graphCount() !=0){
        ui->x_graph->clearGraphs();
    }
    ui->x_graph->addGraph();
    QPen pen_x;
    pen_x.setColor(Qt::red);
    ui->x_graph->graph(0)->setPen(pen_x);
    ui->x_graph->graph(0)->setData(t,x);
    ui->x_graph->rescaleAxes();

    if(ui->y_graph->graphCount() !=0){
        ui->y_graph->clearGraphs();
    }
    ui->y_graph->addGraph();
    ui->y_graph->graph(0)->setData(t,y);
    ui->y_graph->rescaleAxes();

    if(ui->batt_graph->graphCount() !=0){
        ui->batt_graph->clearGraphs();
    }
    ui->batt_graph->addGraph();
    QPen pen_batt;
    pen_batt.setColor(Qt::green);
    ui->batt_graph->graph(0)->setPen(pen_batt);
    ui->batt_graph->graph(0)->setData(t,b);
    ui->batt_graph->rescaleAxes();

    ui->x_graph->replot();
    ui->y_graph->replot();
    ui->batt_graph->replot();

    ui->calc1_bttn->setEnabled(true);
    ui->calc2_bttn->setEnabled(true);
    ui->input_time->setEnabled(true);
    ui->input_t_min->setEnabled(true);
    ui->input_t_max->setEnabled(true);

    ui->plot_bttn->setEnabled(false);
}

void MainWindow::integrate(){
    bool uno = ui->input_t_min->text().isEmpty();
    bool dos = ui->input_t_max->text().isEmpty();
    if(uno != 1 && dos != 1){
        double t_min = ui->input_t_min->text().toDouble();
        double t_max = ui->input_t_max->text().toDouble();

        double index_izq;
        double index_der;

        int interp_izq = 0;
        int interp_der = 0;

        int flag = 0;
        int i = 0;
        while(flag==0){
            if(t[i] == t_min){
                index_izq = i;
                flag = 1;
            }
            if(t[i+1]>t_min){
                index_izq = i+1;
                interp_izq = 1;
                flag = 1;
            }
            i++;
        }

        flag = 0;
        i = 0;
        while(flag==0){
            if(t[i] == t_max){
                index_der = i;
                flag = 1;
            }
            if(t[i+1]>t_max){
                index_der = i;
                interp_der = 1;
                flag = 1;
            }
            i++;
        }

        double s = 0;
        for(i=index_izq; i<index_der; i++){
            s += b[i] * (t[i+1]-t[i]);
        }

        if(interp_izq == 1){
            double b_aux;
            double a = (b[index_izq]-b[(index_izq)-1])/(t[index_izq]-t[(index_izq)-1]);
            double d = t_min - t[(index_izq)-1];
            double c = b[(index_izq)-1];
            b_aux = (a*d)+c;

            s += b_aux * (t[index_izq] - t_min);
        }

        if(interp_der == 1){
            double b_aux;
            double a = (b[(index_der)+1]-b[index_der])/(t[(index_der)+1]-t[index_der]);
            double d = t_max - t[index_der];
            double c = b[index_der];
            b_aux = (a*d)+c;

            s += b_aux * (t[(index_der)+1] - t_max);
        }
        QString number;
        number.setNum(s);
        ui->energy_label->setText(number);
    }
}

void MainWindow::evaluate(){
    double input_t = ui->input_time->text().toDouble();

    int index;
    int interp = 0;
    int flag = 0;
    int i = 0;
    while(flag==0){
        if(t[i]==input_t){
            index = i;
            flag = 1;
        }
        if(t[i+1]>input_t){
            index = i;
            flag = 1;
            interp = 1;
        }
        i++;
    }

    QString n1;
    QString n2;
    QString n3;

    double aux_n1;
    double aux_n2;
    double aux_n3;

    if(interp == 0){
        aux_n1 = x[index];
        aux_n2 = y[index];
        aux_n3 = b[index];
    }
    if(interp == 1){
        aux_n1 = (((x[index+1]-x[index])/(t[index+1]-t[index]))*(input_t-t[index]))+x[index];
        aux_n2 = (((y[index+1]-y[index])/(t[index+1]-t[index]))*(input_t-t[index]))+y[index];
        aux_n3 = (((b[index+1]-b[index])/(t[index+1]-t[index]))*(input_t-t[index]))+b[index];
    }
    n1.setNum(aux_n1);
    n2.setNum(aux_n2);
    n3.setNum(aux_n3);

    ui->x_label->setText(n1);
    ui->y_label->setText(n2);
    ui->bat_label->setText(n3);
}
