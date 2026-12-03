//========================================================================
//  This software is free: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License Version 3,
//  as published by the Free Software Foundation.
//
//  This software is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  Version 3 in the file COPYING that came with this distribution.
//  If not, see <http://www.gnu.org/licenses/>.
//========================================================================
/*!
  \file    VarTreeModel.h
  \brief   C++ Implementation: VarTreeModel
  \author  Stefan Zickler, (C) 2008
*/
#include "VarTreeModel.h"
#include <QCoreApplication>

namespace VarTypes {

  namespace {
    void findItemsRecursive(QStandardItem * node, const QString & text, Qt::CaseSensitivity cs, QList<VarItem *> & result) {
      if (node == nullptr) return;
      int rows = node->rowCount();
      for (int i = 0; i < rows; ++i) {
        QStandardItem * child = node->child(i, 0);
        if (child != nullptr && child->type() == VarItem::VarItemTypeNumber) {
          VarItem * item = static_cast<VarItem *>(child);
          bool matched = item->text().contains(text, cs);
          if (!matched && item->getVarType() != nullptr) {
            matched = QString::fromStdString(item->getVarType()->getName()).contains(text, cs);
          }
          if (matched) {
            result.append(item);
          }
        }
        if (child != nullptr) {
          findItemsRecursive(child, text, cs, result);
        }
      }
    }
  }
  
  VarTreeModel::VarTreeModel() : QStandardItemModel()
  {
    resetViewOptions();
    updateHeader();
  }
  
  VarTreeModel::~VarTreeModel()
  {}
  
  void VarTreeModel::resetViewOptions() {
    vector<GuiColumnFlag> v;
    v.push_back(GUI_COLUMN_FLAG_TREE_NODE|GUI_COLUMN_FLAG_ICON|GUI_COLUMN_FLAG_TEXT_LABEL);
    v.push_back(GUI_COLUMN_FLAG_TEXT_VALUE|GUI_COLUMN_FLAG_EDITABLE|GUI_COLUMN_FLAG_RANGEBARS);
    opts.setColumns(v);
  }
  
  const VarTreeViewOptions * VarTreeModel::getViewOptions() const {
    return &opts;
  }
  
  const QStandardItem * VarTreeModel::itemPrototype () const {
    return 0;
  }
  
  void VarTreeModel::updateHeader() {
    vector<GuiColumnFlag> v=opts.getColumns();
    for (unsigned int i = 0;i<v.size();i++) {
      QStandardItem * head=new QStandardItem();
      if ((v[i] & (GUI_COLUMN_FLAG_TEXT_LABEL)) != 0) {
        head->setText(QCoreApplication::translate("VarTypes", "Variable"));
      } else if ((v[i] & (GUI_COLUMN_FLAG_TEXT_VALUE)) != 0) {
        head->setText(QCoreApplication::translate("VarTypes", "Value"));
      } else {
        head->setText("");
      }
      head->setTextAlignment(Qt::AlignLeft);
      setHorizontalHeaderItem(i,head);
    }
  }

  void VarTreeModel::retranslateUi() {
    updateHeader();
    VarItem::refreshTree(invisibleRootItem());
  }

  QList<VarItem *> VarTreeModel::findItems ( const QString & text, bool case_sensitive ) const {
    QList<VarItem *> result;
    const Qt::CaseSensitivity cs = case_sensitive ? Qt::CaseSensitive : Qt::CaseInsensitive;
    findItemsRecursive(invisibleRootItem(), text, cs, result);
    return result;
  }
  
  QList<VarItem *> VarTreeModel::findItems(const VarType * item) const {
    QList<VarItem *> result;
    if (item!=0) VarItem::searchTree(invisibleRootItem(), item, result);
    return result;
  }
  
  void VarTreeModel::setRootItems(vector<VarType *> items) {
    VarItem::updateTree(invisibleRootItem(),items,getViewOptions(),true);
  }
  
  void VarTreeModel::setRootItem(VarType * item) {
    vector<VarType *> v;
    v.push_back(item);
    setRootItems(v); 
  }
};
