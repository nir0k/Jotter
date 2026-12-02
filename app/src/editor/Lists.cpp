#include "editor/Lists.h"

#include "editor/Commands.h"

#include <QList>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextList>
#include <QTextTable>

#include <limits>

namespace editor {

namespace {

/// Returns whether two blocks are in the same table cell, or both outside tables.
bool sameCell(const QTextBlock &a, const QTextBlock &b)
{
    const QTextCursor first(a);
    const QTextCursor second(b);
    const QTextTable *table = first.currentTable();
    return table == second.currentTable() &&
           (table == nullptr || table->cellAt(first) == table->cellAt(second));
}

/// Makes the list of a block part of the list it follows, as described at mergeLists().
void mergeIntoListBefore(const QTextBlock &block)
{
    const QTextList *list = block.textList();
    if (list == nullptr || listKindOf(list->format()) == ListKind::Numbered) {
        return;
    }
    QTextList *before = listBefore(block, list->format());
    if (before == nullptr || before == list) {
        return;
    }
    // The emptied list is deleted, so its items are collected first.
    QList<QTextBlock> items;
    for (int i = 0; i < list->count(); ++i) {
        items.append(list->item(i));
    }
    for (const QTextBlock &item : items) {
        before->add(item);
    }
}

} // namespace

QTextList *listBefore(const QTextBlock &block, const QTextListFormat &format)
{
    for (QTextBlock previous = block.previous(); previous.isValid();
         previous = previous.previous()) {
        QTextList *list = previous.textList();
        if (list == nullptr || list->format().indent() < format.indent() ||
            !sameCell(previous, block)) {
            return nullptr;
        }
        if (list->format().indent() == format.indent()) {
            if (listKindOf(list->format()) != listKindOf(format)) {
                return nullptr;
            }
            return list;
        }
    }
    return nullptr;
}

void mergeLists(const QTextBlock &first, const QTextBlock &last)
{
    QTextBlock block = first;
    for (; block.isValid() && block.blockNumber() <= last.blockNumber(); block = block.next()) {
        mergeIntoListBefore(block);
    }
    // After the edited blocks, an item can follow one of them only when no item between them is
    // at its level or a shallower one.
    int level = std::numeric_limits<int>::max();
    for (; block.isValid() && block.textList() != nullptr && level > 1; block = block.next()) {
        const int indent = block.textList()->format().indent();
        if (indent < level) {
            level = indent;
            mergeIntoListBefore(block);
        }
    }
}

} // namespace editor
