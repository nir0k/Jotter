#pragma once

class QTextBlock;
class QTextList;
class QTextListFormat;

/// The neighbourhood of lists: which list an item continues, and joining lists that an edit
/// left next to each other.
namespace editor {

/// Returns the list that an item at a block would continue: the one of the nearest item before
/// it at the same level, with only deeper items between them, in the same table cell.
///
/// @param block The block of the item.
/// @param format The item's kind and level.
/// @return nullptr when there is no such item or its list is of another kind.
QTextList *listBefore(const QTextBlock &block, const QTextListFormat &format);

/// Joins the bulleted lists and checklists that an edit left next to each other: each list with
/// an item among the edited blocks, or right after them, becomes part of the list of the same
/// kind and level that it follows. Numbered lists stay apart, since a list that follows another
/// one counts on its own on purpose. Lists elsewhere are left as they are. The caller opens the
/// edit block.
///
/// @param first The first edited block.
/// @param last The last edited block, not before @p first.
void mergeLists(const QTextBlock &first, const QTextBlock &last);

} // namespace editor
