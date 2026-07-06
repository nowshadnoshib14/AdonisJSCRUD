import router from '@adonisjs/core/services/router'
import { middleware } from '#start/kernel'
import { controllers } from '#generated/controllers'
import EmployeesController from '#controllers/employees_controller'

 

 router.on('/').render('pages/home').as('home')

 router
  .group(() => {
    router.get('signup', [controllers.NewAccount, 'create'])
    router.post('signup', [controllers.NewAccount, 'store'])

    router.get('login', [controllers.Session, 'create'])
    router.post('login', [controllers.Session, 'store'])
  })
  .use(middleware.guest())

router
  .group(() => {
    router.post('logout', [controllers.Session, 'destroy'])
  })
  .use(middleware.auth())

router.get('/employees', [EmployeesController, 'index'])

router.get('/employees/create', [EmployeesController, 'create'])
router.post('/employees', [EmployeesController, 'store'])
router.get('/employees/:id/edit', [EmployeesController, 'edit'])
router.post('/employees/:id', [EmployeesController, 'update'])
router.post('/employees/:id/delete', [EmployeesController, 'destroy'])