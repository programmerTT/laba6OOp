#include "paintarea.h"
#include "movecommand.h"
#include "sizecomand.h"
#include <QColorDialog>
#include "group.h"
#include <QJsonArray>
#include <QJsonObject>
#include <QFile>
PaintArea::PaintArea(QWidget *parent)
    : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);
}

// 1. СОБЫТИЕ ОТРИСОВКИ (отрисовывает все объекты из контейнера)
void PaintArea::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);

    for (int i = 0; i < storage.count(); ++i) {
        std::shared_ptr<Shape> p = storage.get(i);
        if (p) {
            p->draw(painter);
        }
    }
}
bool PaintArea::save(QString path){
    QJsonObject root;
    QJsonArray shapes;
    std::shared_ptr<Shape> inp;

    for (int i = 0; i<storage.count(); i++){
        inp = storage.get(i);
        shapes.append(inp->save());
    }
    root["shapes"] = shapes;
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return false;

    QJsonDocument document(root);

    file.write(document.toJson(QJsonDocument::Indented));
    qDebug()<<"save suc";
    return true;
}
bool PaintArea::load(QString name){
    QFile file(name);

    if (!file.open(QIODevice::ReadOnly))
        return false;

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError error;

    QJsonDocument document =
        QJsonDocument::fromJson(data, &error);

    if (error.error != QJsonParseError::NoError ||
        !document.isObject())
    {
        return false;
    }

    QJsonObject root = document.object();

    QJsonArray shapesArray = root["shapes"].toArray();

    JsonShapeFactory factory;

    for (const QJsonValue& value : shapesArray)
    {
        if (!value.isObject())
            return false;

        auto shape = factory.createShape(value.toObject());

        if (!shape)
            return false;

        storage.add(shape);
    }

    update();

    return true;
}
void PaintArea::CreateGroup(){
    auto h = std::make_shared<group>();
    std::shared_ptr<Shape> in;
    for (int i =storage.count()-1; i>=0;i--){
        in = storage.get(i);
        if (in ->isSelected()){
            h->add(storage.extract(i));
        }
    }
    h->setsel(true);
    storage.add(std::move(h));
    update();
}
void PaintArea::UnGroup(){
    for (int i =storage.count()-1; i>=0;i--){
        auto in = storage.get(i);
        auto groupp = std::dynamic_pointer_cast<group>(in);
        if (groupp&&groupp ->isSelected()){
            auto a  =groupp->ungrop();

            storage.extract(i);

            for (auto& i : a){
                storage.add(i);
            }
        }

    }
    update();
}
void PaintArea::SetTool(ShapeType in ){
    tool = in;
}
void PaintArea::SetColor(){
    QPen pen = QPen(QColorDialog::getColor(Qt::cyan, nullptr, "Выберите цвет обводки"),2);
    QBrush brush = QBrush(QColorDialog::getColor(Qt::cyan, nullptr, "Выберите цвет заливки"));

    for (int i = 0; i<storage.count();i++){
        std::shared_ptr<Shape> p = storage.get(i);
        if (p->isSelected()){
            p->setColor(pen, brush);
        }
    }
}
void PaintArea::mousePressEvent(QMouseEvent *event) {

    if (event->button() != Qt::LeftButton ) {
        QWidget::mousePressEvent(event);
        return;
    }

    const QPoint pos = event->pos();
    const bool ctrl = event->modifiers() & Qt::ControlModifier;

    if (auto hit = storage.topAt(pos)) {
        if (ctrl) {
            hit->toggsel();
        } else {
            storage.UnSelect();
            hit->setsel(true);
        }
    } else if (!ctrl) {
        storage.UnSelect();
        if (auto s = factory::createShape(tool, pos.x(), pos.y())) {
            s->cage(size(), 0,0);
            storage.add(s);
        }
    }

    update();
}
void PaintArea::resizeEvent(QResizeEvent *event){
    QWidget::resizeEvent(event);
    for (int i = storage.count()-1; i>=0; i--){
        std::shared_ptr o = storage.get(i);
        o->cage(event->size(), o->center().x(), o->center().y());
    }
}
void PaintArea::keyPressEvent(QKeyEvent *event) {
    int dx=0,dy=0 ,dxSize=0, dySize=0;
    std::string flag ="";
    switch (event->key())
    {
    case Qt::Key_D: dx=10;flag = "pos";break;
        case Qt::Key_W: dy=-10;flag = "pos";break;
        case Qt::Key_S: dy=10;flag = "pos";break;
        case Qt::Key_A: dx=-10; flag = "pos";break;
        case Qt::Key_Up: dySize =2;flag = "size";break;
        case Qt::Key_Down: dySize=-2;flag = "size";break;
        case Qt::Key_Left: dxSize =2;flag="size";break;
        case Qt::Key_Right: dxSize =-2;flag="size";break;
        case Qt::Key_Delete:storage.removeAllSelect();update();break;
        case Qt::Key_Z: {
            if (!history.empty())
            {
                history.top()->unexecute();
                history.pop();
                update();
            }
        }break;
        default: {QWidget::keyPressEvent(event);}
    }
    if (flag==""){
        return;
    };


    if (flag =="pos")
    {
        auto comand = std::make_unique<moveCommand>( dx,dy);
        comand->execute(storage, PaintArea::size());
        update();
        history.push(std::move(comand));
    }else if(flag =="size"){
        auto comand = std::make_unique<sizecomand>(dxSize,dySize);
        comand->execute(storage,PaintArea::size());
        update();
        history.push(std::move(comand));
    }


}