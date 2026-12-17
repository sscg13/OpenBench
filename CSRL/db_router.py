class CSRLRouter:
    """Route all CSRL models exclusively to the isolated 'csrl' database."""

    app_label = 'CSRL'
    db_alias = 'csrl'

    def db_for_read(self, model, **hints):
        if model._meta.app_label == self.app_label:
            return self.db_alias
        return None

    def db_for_write(self, model, **hints):
        if model._meta.app_label == self.app_label:
            return self.db_alias
        return None

    def allow_relation(self, obj1, obj2, **hints):
        a1 = obj1._meta.app_label == self.app_label
        a2 = obj2._meta.app_label == self.app_label
        if a1 or a2:
            return a1 and a2
        return None

    def allow_migrate(self, db, app_label, model_name=None, **hints):
        if app_label == self.app_label:
            return db == self.db_alias
        if db == self.db_alias:
            return False
        return None
