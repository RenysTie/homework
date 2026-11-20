struct Node{
  char* String;
  Node* next;
};

struct Stack{
  Node* top = nullptr;
  int size = 0;
};

void Push(Stack* stack, const char* str){
  if (stack != nullptr and str != nullptr){
    int len = 0;
    while (str[len] != '\0'){
      len++;
    }

    char* copy = new char[len + 1];

    for (int i = 0; i <= len; i++){
      copy[i] = str[i];
    }

    Node* NewNode = new Node;        
    (*NewNode).String = copy;            
    (*NewNode).next = (*stack).top;    

    (*stack).top = NewNode;
    (*stack).size++;
  }

  
}

void Pop(Stack* stack){
  if (stack != nullptr and (*stack).top != nullptr){
    Node* OldNode = (*stack).top;
    (*stack).top = (*OldNode).next;

    delete[] (*OldNode).String;
    delete OldNode;
    (*stack).size--;
  }
}

const char* Top(const Stack* stack){
  if (stack == nullptr or (*stack).top == nullptr){
    return nullptr;
  }
  else{
    return (*(*stack).top).String;
  }
  
}

int Size(const Stack* stack){
  if (stack == nullptr){
    return 0;
  }
  else{
    return (*stack).size;
  }
  
}

void Clear(Stack* stack){
  if (stack == nullptr){
    return;
  }
  while ((*stack).top != nullptr){
    Pop(stack);
  }
}
