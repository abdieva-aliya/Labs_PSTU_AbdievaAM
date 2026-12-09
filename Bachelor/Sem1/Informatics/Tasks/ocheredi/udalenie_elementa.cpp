void Pop(Queue* queue) {
    if (queue == nullptr || queue->head == nullptr) {
        return;
    }
    Node* temp = queue->head;
    queue->head = temp->next;
    if (queue->size > 0) {
        queue->size--;
    }
    delete temp;
    if (queue->head == nullptr) {
        queue->tail = nullptr;
    }
}